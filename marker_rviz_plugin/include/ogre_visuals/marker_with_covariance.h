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

#ifndef MARKER_RVIZ_PLUGIN__OGRE_VISUALS__MARKER_WITH_COVARIANCE_H_
#define MARKER_RVIZ_PLUGIN__OGRE_VISUALS__MARKER_WITH_COVARIANCE_H_

#include <array>
#include <memory>

#include "ogre_visuals/marker.h"

namespace rviz_rendering
{
class Shape;
}  // namespace rviz_rendering

namespace marker_rviz_plugin
{

class MarkerWithCovariance : public Marker
{
public:
  MarkerWithCovariance(
    Ogre::SceneManager * scene_manager, Ogre::SceneNode * parent_node = nullptr, int id = -1);

  ~MarkerWithCovariance() override;

  /// row-major 6x6 covariance: x, y, z, rotation about X, rotation about Y, rotation about Z
  void setCovarianceMatrix(const std::array<double, 36> & m);

  void setScale(const Ogre::Vector3 & scale) override;

protected:
  Ogre::SceneNode * variance_pos_parent_;
  std::unique_ptr<rviz_rendering::Shape> variance_pos_;
  std::unique_ptr<rviz_rendering::Shape> variance_rpy_[3];
};

}  // namespace marker_rviz_plugin

#endif  // MARKER_RVIZ_PLUGIN__OGRE_VISUALS__MARKER_WITH_COVARIANCE_H_
