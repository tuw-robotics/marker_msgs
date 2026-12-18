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

#include "marker_with_covariance_array/marker_with_covariance_array_visual.h"

#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

namespace marker_rviz_plugin
{

MarkerWithCovarianceArrayVisual::MarkerWithCovarianceArrayVisual(
  Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node)
: frame_node_(parent_node->createChildSceneNode()),
  scene_manager_(scene_manager),
  show_axes_(true),
  show_marker_(true),
  show_label_(true),
  color_label_(170.0f / 255.0f, 170.0f / 255.0f, 170.0f / 255.0f),
  scale_(1.0f)
{
}

MarkerWithCovarianceArrayVisual::~MarkerWithCovarianceArrayVisual()
{
  // The markers own child nodes of frame_node_, so destroy them first
  markers_.clear();
  scene_manager_->destroySceneNode(frame_node_);
}

void MarkerWithCovarianceArrayVisual::setMessage(const marker_msgs::msg::MarkerWithCovarianceArray & msg)
{
  markers_.clear();
  markers_.reserve(msg.markers.size());

  for (const auto & marker_cov : msg.markers) {
    const auto & marker = marker_cov.marker;
    const auto & p = marker.pose.position;
    const auto & q = marker.pose.orientation;

    int id = -1;
    if (!marker.ids.empty()) {
      id = marker.ids[0];
    }

    auto m = std::make_unique<MarkerWithCovariance>(scene_manager_, frame_node_, id);
    m->setPosition(Ogre::Vector3(p.x, p.y, p.z));
    m->setOrientation(Ogre::Quaternion(q.w, q.x, q.y, q.z));
    m->setShowMarker(show_marker_);
    m->setShowAxes(show_axes_);
    m->setShowLabel(show_label_);
    m->setColorLabel(color_label_);
    m->setScale(Ogre::Vector3(scale_, scale_, scale_));
    m->setCovarianceMatrix(marker_cov.covariance);
    markers_.push_back(std::move(m));
  }
}

void MarkerWithCovarianceArrayVisual::clear()
{
  markers_.clear();
}

void MarkerWithCovarianceArrayVisual::setFramePosition(const Ogre::Vector3 & position)
{
  frame_node_->setPosition(position);
}

void MarkerWithCovarianceArrayVisual::setFrameOrientation(const Ogre::Quaternion & orientation)
{
  frame_node_->setOrientation(orientation);
}

void MarkerWithCovarianceArrayVisual::setShowAxes(bool showAxes)
{
  show_axes_ = showAxes;
  for (auto & m : markers_) {
    m->setShowAxes(show_axes_);
  }
}

void MarkerWithCovarianceArrayVisual::setShowMarker(bool showMarker)
{
  show_marker_ = showMarker;
  for (auto & m : markers_) {
    m->setShowMarker(show_marker_);
  }
}

void MarkerWithCovarianceArrayVisual::setShowLabel(bool showLabel)
{
  show_label_ = showLabel;
  for (auto & m : markers_) {
    m->setShowLabel(show_label_);
  }
}

void MarkerWithCovarianceArrayVisual::setColorLabel(const Ogre::ColourValue & color)
{
  color_label_ = color;
  for (auto & m : markers_) {
    m->setColorLabel(color_label_);
  }
}

void MarkerWithCovarianceArrayVisual::setScale(float scale)
{
  scale_ = scale;
  for (auto & m : markers_) {
    m->setScale(Ogre::Vector3(scale_, scale_, scale_));
  }
}

}  // namespace marker_rviz_plugin
