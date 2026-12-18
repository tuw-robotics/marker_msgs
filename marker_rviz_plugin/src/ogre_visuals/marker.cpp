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

#include "ogre_visuals/marker.h"

#include <sstream>
#include <string>

#include <OgreEntity.h>
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include <OgreResourceGroupManager.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTechnique.h>
#include <OgreTextureUnitState.h>

#include "ament_index_cpp/get_package_share_path.hpp"
#include "rviz_rendering/objects/axes.hpp"
#include "rviz_rendering/objects/movable_text.hpp"

namespace marker_rviz_plugin
{

namespace
{
const char kResourceGroup[] = "marker_rviz_plugin";
const char kPlaneMesh[] = "marker_rviz_plugin/image_plane";
const char kPlaneMaterial[] = "marker_rviz_plugin/image_plane_material";
const char kPlaneTexture[] = "marker_rect_icon.png";
}  // namespace

void Marker::loadResources()
{
  // Add the plugin media folder to Ogre so the marker texture can be found
  auto & resource_group_manager = Ogre::ResourceGroupManager::getSingleton();
  if (!resource_group_manager.resourceGroupExists(kResourceGroup)) {
    const auto textures =
      ament_index_cpp::get_package_share_path("marker_rviz_plugin") / "media" / "textures";
    resource_group_manager.addResourceLocation(textures.string(), "FileSystem", kResourceGroup);
    resource_group_manager.initialiseResourceGroup(kResourceGroup);
  }

  if (Ogre::MeshManager::getSingleton().resourceExists(kPlaneMesh, kResourceGroup)) {
    return;
  }

  // Create image plane mesh
  Ogre::Plane image_plane;
  image_plane.normal = Ogre::Vector3::UNIT_Z;
  image_plane.d = 0;

  Ogre::MeshManager::getSingleton().createPlane(
    kPlaneMesh, kResourceGroup, image_plane,
    1.0, 1.0,
    1, 1, true, 1,
    1.0, 1.0,
    Ogre::Vector3::UNIT_X);

  // Create image material and load texture
  Ogre::MaterialPtr material =
    Ogre::MaterialManager::getSingleton().create(kPlaneMaterial, kResourceGroup);
  material->setCullingMode(Ogre::CULL_NONE);
  material->setSceneBlending(Ogre::SBT_REPLACE);
  material->setReceiveShadows(false);
  material->getTechnique(0)->setLightingEnabled(false);

  Ogre::TextureUnitState * tu =
    material->getTechnique(0)->getPass(0)->createTextureUnitState();
  tu->setTextureName(kPlaneTexture);
  tu->setTextureFiltering(Ogre::TFO_NONE);
  tu->setAlphaOperation(Ogre::LBX_SOURCE1, Ogre::LBS_MANUAL, Ogre::LBS_CURRENT, 0.0);
}

Marker::Marker(Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node, int id)
: rviz_rendering::Object(scene_manager)
{
  loadResources();

  if (!parent_node) {
    parent_node = scene_manager_->getRootSceneNode();
  }

  scene_node_ = parent_node->createChildSceneNode();

  marker_node_ = scene_node_->createChildSceneNode();
  marker_entity_ = scene_manager_->createEntity(kPlaneMesh);
  marker_entity_->setCastShadows(false);
  marker_entity_->setMaterialName(kPlaneMaterial, kResourceGroup);
  marker_node_->attachObject(marker_entity_);
  marker_node_->setScale(1.0, 1.0, 1.0);

  axes_ = std::make_unique<rviz_rendering::Axes>(scene_manager_, scene_node_, 0.7f, 0.07f);

  std::stringstream ss;
  if (id >= 0) {
    ss << "#" << id;
  } else {
    ss << "-";
  }
  text_ = std::make_unique<rviz_rendering::MovableText>(ss.str(), "Liberation Sans", 0.4f);
  text_->setTextAlignment(
    rviz_rendering::MovableText::H_CENTER, rviz_rendering::MovableText::V_BELOW);
  text_->setColor(Ogre::ColourValue(0.70f, 0.70f, 0.70f));

  text_node_ = scene_node_->createChildSceneNode();
  text_node_->setPosition(0.20f, 0.20f, 0.30f);
  text_node_->attachObject(text_.get());
}

Marker::~Marker()
{
  axes_.reset();  // destroys its own scene node

  text_node_->detachAllObjects();
  text_.reset();
  scene_manager_->destroySceneNode(text_node_);

  marker_node_->detachAllObjects();
  scene_manager_->destroyEntity(marker_entity_);
  scene_manager_->destroySceneNode(marker_node_);

  scene_manager_->destroySceneNode(scene_node_);
}

void Marker::setShowAxes(bool showAxes)
{
  axes_->getSceneNode()->setVisible(showAxes);
}

void Marker::setShowMarker(bool showMarker)
{
  marker_entity_->setVisible(showMarker);
}

void Marker::setShowLabel(bool showLabel)
{
  text_node_->setVisible(showLabel);
}

void Marker::setColorLabel(const Ogre::ColourValue & color)
{
  text_->setColor(color);
}

void Marker::setColor(float, float, float, float) {}

void Marker::setPosition(const Ogre::Vector3 & position)
{
  scene_node_->setPosition(position);
}

void Marker::setOrientation(const Ogre::Quaternion & orientation)
{
  scene_node_->setOrientation(orientation);
}

void Marker::setScale(const Ogre::Vector3 & scale)
{
  scene_node_->setScale(scale);
}

const Ogre::Vector3 & Marker::getPosition()
{
  return scene_node_->getPosition();
}

const Ogre::Quaternion & Marker::getOrientation()
{
  return scene_node_->getOrientation();
}

void Marker::setUserData(const Ogre::Any & data)
{
  axes_->setUserData(data);
  marker_entity_->getUserObjectBindings().setUserAny(data);
}

}  // namespace marker_rviz_plugin
