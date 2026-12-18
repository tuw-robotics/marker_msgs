/*
 * Copyright (c) 2012, Willow Garage, Inc.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     * Neither the name of the Willow Garage, Inc. nor the names of its
 *       contributors may be used to endorse or promote products derived from
 *       this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef MARKER_RVIZ_PLUGIN__MARKER_WITH_COVARIANCE_ARRAY__MARKER_WITH_COVARIANCE_ARRAY_VISUAL_H_
#define MARKER_RVIZ_PLUGIN__MARKER_WITH_COVARIANCE_ARRAY__MARKER_WITH_COVARIANCE_ARRAY_VISUAL_H_

#include <memory>
#include <vector>

#include "marker_msgs/msg/marker_with_covariance_array.hpp"
#include "ogre_visuals/marker_with_covariance.h"

namespace marker_rviz_plugin
{

class MarkerWithCovarianceArrayVisual
{
public:
  MarkerWithCovarianceArrayVisual(Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node);

  virtual ~MarkerWithCovarianceArrayVisual();

  // Configure the visual to show the data in the message.
  void setMessage(const marker_msgs::msg::MarkerWithCovarianceArray & msg);

  // Remove all markers.
  void clear();

  // Set the pose of the coordinate frame the message refers to.
  void setFramePosition(const Ogre::Vector3 & position);

  void setFrameOrientation(const Ogre::Quaternion & orientation);

  void setShowAxes(bool showAxes);

  void setShowMarker(bool showMarker);

  void setShowLabel(bool showLabel);

  void setScale(float scale);

  void setColorLabel(const Ogre::ColourValue & color);

private:
  std::vector<std::unique_ptr<MarkerWithCovariance>> markers_;

  Ogre::SceneNode * frame_node_;
  Ogre::SceneManager * scene_manager_;

  bool show_axes_;
  bool show_marker_;
  bool show_label_;
  Ogre::ColourValue color_label_;
  float scale_;
};

}  // namespace marker_rviz_plugin

#endif  // MARKER_RVIZ_PLUGIN__MARKER_WITH_COVARIANCE_ARRAY__MARKER_WITH_COVARIANCE_ARRAY_VISUAL_H_
