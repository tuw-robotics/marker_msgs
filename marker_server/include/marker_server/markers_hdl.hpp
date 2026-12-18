#ifndef MARKER_SERVER__MARKERS_HDL_HPP_
#define MARKER_SERVER__MARKERS_HDL_HPP_

#include <string>

#include "marker_msgs/msg/marker_with_covariance.hpp"
#include "marker_msgs/msg/marker_with_covariance_array.hpp"

namespace marker_server
{
/**
 * Handles the known (landmark) markers.
 * Reads the known_markers.yml format (e.g. tuw_selfloc_ekf2d/config/selfloc/known_markers.yml)
 * into a marker_msgs/MarkerWithCovarianceArray.
 *
 * Each marker pose is given by position (x, y, z) and orientation (roll, pitch, yaw) [rad],
 * R = Rz(yaw) * Ry(pitch) * Rx(roll); roll and pitch are optional (zero if missing).
 * With roll = pitch = 0 the x-axis of the marker pose points in the direction the marker face is looking.
 * The covariance is the optional top-level 'covariance' of the file, which a marker can override
 * with its own 'covariance'. Both are given either as 6 values (diagonal: variances of
 * x, y, z, roll, pitch, yaw) or as 36 values (full 6x6 matrix, row-major); missing means zero.
 */
class MarkersHdl
{
public:
  MarkersHdl() = default;

  /**
   * Reads a known_markers.yml file and replaces the currently loaded markers.
   * @param path file to read
   * @throws std::runtime_error if the file cannot be read or is malformed
   */
  void load(const std::string & path);

  /// all known markers, header.frame_id is set from the file (stamp is zero)
  const marker_msgs::msg::MarkerWithCovarianceArray & markers() const {return markers_;}

  /// known marker with the given id or nullptr if there is none
  const marker_msgs::msg::MarkerWithCovariance * find(int id) const;

  /// file the markers were loaded from
  const std::string & path() const {return path_;}

private:
  marker_msgs::msg::MarkerWithCovarianceArray markers_;
  std::string path_;
};

}  // namespace marker_server
#endif  // MARKER_SERVER__MARKERS_HDL_HPP_
