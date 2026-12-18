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

#ifndef MARKER_RVIZ_PLUGIN__OGRE_VISUALS__MARKER_H_
#define MARKER_RVIZ_PLUGIN__OGRE_VISUALS__MARKER_H_

#include <memory>

#include <OgreColourValue.h>
#include <OgreQuaternion.h>
#include <OgreVector.h>

#include "rviz_rendering/objects/object.hpp"

namespace Ogre
{
class SceneManager;
class SceneNode;
class Entity;
class Any;
}  // namespace Ogre

namespace rviz_rendering
{
class Axes;
class MovableText;
}  // namespace rviz_rendering

namespace marker_rviz_plugin
{

class Marker : public rviz_rendering::Object
{
public:
  /// Registers the plugin's media folder with Ogre and creates the mesh and material of the
  /// marker image. Call it once Ogre is running, e.g. in Display::onInitialize().
  /// Further calls do nothing.
  static void loadResources();

  Marker(Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node = nullptr, int id = -1);

  ~Marker() override;

  void setShowAxes(bool showAxes);

  void setShowMarker(bool showMarker);

  void setShowLabel(bool showLabel);

  void setColorLabel(const Ogre::ColourValue & color);

  void setColor(float r, float g, float b, float a) override;

  void setOrientation(const Ogre::Quaternion & orientation) override;

  void setPosition(const Ogre::Vector3 & position) override;

  void setScale(const Ogre::Vector3 & scale) override;

  const Ogre::Vector3 & getPosition() override;

  const Ogre::Quaternion & getOrientation() override;

  void setUserData(const Ogre::Any & data) override;

protected:
  Ogre::SceneNode * scene_node_;
  Ogre::SceneNode * marker_node_;

  Ogre::Entity * marker_entity_;
  std::unique_ptr<rviz_rendering::Axes> axes_;
  std::unique_ptr<rviz_rendering::MovableText> text_;
  Ogre::SceneNode * text_node_;
};

}  // namespace marker_rviz_plugin

#endif  // MARKER_RVIZ_PLUGIN__OGRE_VISUALS__MARKER_H_
