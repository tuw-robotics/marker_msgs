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

#include "marker_with_covariance_array/marker_with_covariance_array_display.h"

#include "rviz_common/display_context.hpp"
#include "rviz_common/frame_manager_iface.hpp"
#include "rviz_common/properties/bool_property.hpp"
#include "rviz_common/properties/color_property.hpp"
#include "rviz_common/properties/float_property.hpp"

#include "marker_with_covariance_array/marker_with_covariance_array_visual.h"

namespace marker_rviz_plugin
{

MarkerWithCovarianceArrayDisplay::MarkerWithCovarianceArrayDisplay()
{
  show_axes_property_ = new rviz_common::properties::BoolProperty(
    "Show Axes", true, "Show or hide axes.", this, SLOT(updateVisual()));
  show_marker_property_ = new rviz_common::properties::BoolProperty(
    "Show Marker", false, "Show or hide marker image.", this, SLOT(updateVisual()));
  show_label_property_ = new rviz_common::properties::BoolProperty(
    "Show Label", true, "Show or hide marker label.", this, SLOT(updateVisual()));
  color_label_property_ = new rviz_common::properties::ColorProperty(
    "Color Label", QColor(170, 170, 170), "Color id label", this, SLOT(updateVisual()));
  marker_size_property_ = new rviz_common::properties::FloatProperty(
    "Marker Size", 0.3f, "Size of the marker image.", this, SLOT(updateVisual()));
  marker_size_property_->setMin(0);
}

MarkerWithCovarianceArrayDisplay::~MarkerWithCovarianceArrayDisplay() = default;

void MarkerWithCovarianceArrayDisplay::onInitialize()
{
  MFDClass::onInitialize();
  visual_ = std::make_unique<MarkerWithCovarianceArrayVisual>(scene_manager_, scene_node_);
  updateVisual();
}

void MarkerWithCovarianceArrayDisplay::reset()
{
  MFDClass::reset();
  if (visual_) {
    visual_->clear();
  }
}

void MarkerWithCovarianceArrayDisplay::updateVisual()
{
  if (!visual_) {
    return;
  }
  visual_->setShowAxes(show_axes_property_->getBool());
  visual_->setShowMarker(show_marker_property_->getBool());
  visual_->setShowLabel(show_label_property_->getBool());
  visual_->setColorLabel(color_label_property_->getOgreColor());
  visual_->setScale(marker_size_property_->getFloat());
  context_->queueRender();
}

void MarkerWithCovarianceArrayDisplay::processMessage(
  marker_msgs::msg::MarkerWithCovarianceArray::ConstSharedPtr msg)
{
  // Pose of the message frame relative to the fixed frame
  Ogre::Quaternion orientation;
  Ogre::Vector3 position;
  if (!context_->getFrameManager()->getTransform(msg->header, position, orientation)) {
    setMissingTransformToFixedFrame(msg->header.frame_id);
    return;
  }
  setTransformOk();

  visual_->setMessage(*msg);
  visual_->setFramePosition(position);
  visual_->setFrameOrientation(orientation);

  context_->queueRender();
}

}  // namespace marker_rviz_plugin

#include <pluginlib/class_list_macros.hpp>  // NOLINT
PLUGINLIB_EXPORT_CLASS(marker_rviz_plugin::MarkerWithCovarianceArrayDisplay, rviz_common::Display)
