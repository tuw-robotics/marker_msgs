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

#ifndef MARKER_RVIZ_PLUGIN__MARKER_WITH_COVARIANCE_ARRAY__MARKER_WITH_COVARIANCE_ARRAY_DISPLAY_H_
#define MARKER_RVIZ_PLUGIN__MARKER_WITH_COVARIANCE_ARRAY__MARKER_WITH_COVARIANCE_ARRAY_DISPLAY_H_

#include <memory>

#include "marker_msgs/msg/marker_with_covariance_array.hpp"
#include "rviz_common/message_filter_display.hpp"

namespace rviz_common
{
namespace properties
{
class BoolProperty;
class ColorProperty;
class FloatProperty;
}  // namespace properties
}  // namespace rviz_common

namespace marker_rviz_plugin
{

class MarkerWithCovarianceArrayVisual;

/// Displays position, orientation, id and covariance of the markers in a
/// marker_msgs/MarkerWithCovarianceArray message.
class MarkerWithCovarianceArrayDisplay
  : public rviz_common::MessageFilterDisplay<marker_msgs::msg::MarkerWithCovarianceArray>
{
  Q_OBJECT

public:
  MarkerWithCovarianceArrayDisplay();

  ~MarkerWithCovarianceArrayDisplay() override;

protected:
  void onInitialize() override;

  void reset() override;

  void processMessage(marker_msgs::msg::MarkerWithCovarianceArray::ConstSharedPtr msg) override;

private Q_SLOTS:
  void updateVisual();

private:
  rviz_common::properties::BoolProperty * show_axes_property_;
  rviz_common::properties::BoolProperty * show_marker_property_;
  rviz_common::properties::BoolProperty * show_label_property_;
  rviz_common::properties::ColorProperty * color_label_property_;
  rviz_common::properties::FloatProperty * marker_size_property_;

  std::unique_ptr<MarkerWithCovarianceArrayVisual> visual_;
};

}  // namespace marker_rviz_plugin

#endif  // MARKER_RVIZ_PLUGIN__MARKER_WITH_COVARIANCE_ARRAY__MARKER_WITH_COVARIANCE_ARRAY_DISPLAY_H_
