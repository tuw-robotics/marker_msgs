/*
 * Copyright (c) 2016, Lukas Pfeifhofer <lukas.pfeifhofer@devlabs.pro>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors
 * may be used to endorse or promote products derived from this software without
 * specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include "ogre_visuals/marker_with_covariance.h"

#include <algorithm>
#include <cmath>

#include <OgreMatrix3.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTechnique.h>

#include "rviz_rendering/objects/shape.hpp"

namespace marker_rviz_plugin
{

namespace
{
constexpr float kShapeWidthMin = 0.005f;  // Avoid a completely flat sphere/cylinder

// 2 sigma extent of a variance, at least kShapeWidthMin
float extent(Ogre::Real variance)
{
  return std::max(2.0f * std::sqrt(std::max(variance, Ogre::Real(0))), kShapeWidthMin);
}
}  // namespace

MarkerWithCovariance::MarkerWithCovariance(
  Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node, int id)
: Marker(scene_manager, parent_node, id)
{
  variance_pos_parent_ = scene_node_->getParentSceneNode()->createChildSceneNode();

  variance_pos_ = std::make_unique<rviz_rendering::Shape>(
    rviz_rendering::Shape::Sphere, scene_manager_, variance_pos_parent_);
  variance_pos_->setColor(Ogre::ColourValue(1.0f, 1.0f, 0.0f, 0.9f));
  variance_pos_->getMaterial()->setReceiveShadows(false);

  for (auto & shape : variance_rpy_) {
    shape = std::make_unique<rviz_rendering::Shape>(
      rviz_rendering::Shape::Cylinder, scene_manager_, scene_node_);
    shape->setColor(Ogre::ColourValue(1.0f, 85.0f / 255.0f, 1.0f, 0.6f));
    shape->getMaterial()->setReceiveShadows(false);
  }
}

MarkerWithCovariance::~MarkerWithCovariance()
{
  // the shapes destroy their own scene nodes, which are children of the nodes destroyed below
  variance_pos_.reset();
  for (auto & shape : variance_rpy_) {
    shape.reset();
  }
  scene_manager_->destroySceneNode(variance_pos_parent_);
}

void MarkerWithCovariance::setCovarianceMatrix(const std::array<double, 36> & m)
{
  Ogre::Real eigenvalues[3];
  Ogre::Vector3 eigenvectors[3];

  // Position
  Ogre::Matrix3 cov_xyz(
    m[6 * 0 + 0], m[6 * 0 + 1], m[6 * 0 + 2],
    m[6 * 1 + 0], m[6 * 1 + 1], m[6 * 1 + 2],
    m[6 * 2 + 0], m[6 * 2 + 1], m[6 * 2 + 2]);
  cov_xyz.EigenSolveSymmetric(eigenvalues, eigenvectors);

  variance_pos_parent_->setPosition(scene_node_->getPosition());
  variance_pos_->setOrientation(
    Ogre::Quaternion(eigenvectors[0], eigenvectors[1], eigenvectors[2]));
  variance_pos_->setScale(
    Ogre::Vector3(extent(eigenvalues[0]), extent(eigenvalues[1]), extent(eigenvalues[2])));

  // Roll
  Ogre::Matrix3 cov_roll(
    m[6 * 4 + 4], m[6 * 4 + 5], 0,
    m[6 * 5 + 4], m[6 * 5 + 5], 0,
    0, 0, 0);
  cov_roll.EigenSolveSymmetric(eigenvalues, eigenvectors);

  Ogre::Quaternion o = Ogre::Quaternion::IDENTITY;
  o = o * Ogre::Quaternion(Ogre::Degree(90), Ogre::Vector3::UNIT_Z);
  o = o * Ogre::Quaternion(Ogre::Degree(90), Ogre::Vector3::UNIT_Y);
  o = o * Ogre::Quaternion(
    Ogre::Matrix3(
      1, 0, 0,
      0, eigenvectors[0][0], eigenvectors[0][1],
      0, eigenvectors[1][0], eigenvectors[1][1]));

  variance_rpy_[0]->setOrientation(o);
  variance_rpy_[0]->setPosition(Ogre::Vector3(0.7f, 0.0f, 0.0f));
  variance_rpy_[0]->setScale(
    Ogre::Vector3(extent(eigenvalues[0]), kShapeWidthMin, extent(eigenvalues[1])));

  // Pitch
  Ogre::Matrix3 cov_pitch(
    m[6 * 3 + 3], m[6 * 3 + 5], 0,
    m[6 * 5 + 3], m[6 * 5 + 5], 0,
    0, 0, 0);
  cov_pitch.EigenSolveSymmetric(eigenvalues, eigenvectors);

  o = Ogre::Quaternion::IDENTITY;
  o = o * Ogre::Quaternion(Ogre::Degree(90), Ogre::Vector3::UNIT_Y);
  o = o * Ogre::Quaternion(
    Ogre::Matrix3(
      eigenvectors[0][0], 0, eigenvectors[0][1],
      0, 1, 0,
      0, eigenvectors[1][0], eigenvectors[1][1]));

  variance_rpy_[1]->setOrientation(o);
  variance_rpy_[1]->setPosition(Ogre::Vector3(0.0f, 0.7f, 0.0f));
  variance_rpy_[1]->setScale(
    Ogre::Vector3(extent(eigenvalues[0]), kShapeWidthMin, extent(eigenvalues[1])));

  // Yaw
  Ogre::Matrix3 cov_yaw(
    m[6 * 3 + 3], m[6 * 3 + 4], 0,
    m[6 * 4 + 3], m[6 * 4 + 4], 0,
    0, 0, 0);
  cov_yaw.EigenSolveSymmetric(eigenvalues, eigenvectors);

  o = Ogre::Quaternion::IDENTITY;
  o = o * Ogre::Quaternion(Ogre::Degree(90), Ogre::Vector3::UNIT_X);
  o = o * Ogre::Quaternion(
    Ogre::Matrix3(
      eigenvectors[0][0], eigenvectors[0][1], 0,
      eigenvectors[1][0], eigenvectors[1][1], 0,
      0, 0, 1));

  variance_rpy_[2]->setOrientation(o);
  variance_rpy_[2]->setPosition(Ogre::Vector3(0.0f, 0.0f, 0.7f));
  variance_rpy_[2]->setScale(
    Ogre::Vector3(extent(eigenvalues[0]), kShapeWidthMin, extent(eigenvalues[1])));
}

void MarkerWithCovariance::setScale(const Ogre::Vector3 & scale)
{
  Marker::setScale(scale);
  variance_pos_parent_->setScale(scale);
}

}  // namespace marker_rviz_plugin
