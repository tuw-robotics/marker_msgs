#include "marker_server/markers_hdl.hpp"

#include <algorithm>
#include <array>
#include <set>
#include <stdexcept>

#include "tf2/LinearMath/Quaternion.hpp"
#include "yaml-cpp/yaml.h"

using namespace marker_server;

namespace
{
/**
 * Reads a covariance given either as 6 values (diagonal: variances of x, y, z, roll, pitch, yaw)
 * or as 36 values (full 6x6 matrix, row-major).
 */
std::array<double, 36> read_covariance(const YAML::Node & node)
{
  if (!node.IsSequence() || (node.size() != 6 && node.size() != 36)) {
    throw std::runtime_error("'covariance' must be a list of 6 (diagonal) or 36 (6x6 row-major) values");
  }
  std::array<double, 36> cov{};
  if (node.size() == 6) {
    for (size_t i = 0; i < 6; i++) {
      cov[i * 6 + i] = node[i].as<double>();
    }
  } else {
    for (size_t i = 0; i < 36; i++) {
      cov[i] = node[i].as<double>();
    }
  }
  return cov;
}
}  // namespace

void MarkersHdl::load(const std::string & path)
{
  YAML::Node root;
  try {
    root = YAML::LoadFile(path);
  } catch (const YAML::Exception & ex) {
    throw std::runtime_error("cannot read known markers file [" + path + "]: " + ex.what());
  }

  marker_msgs::msg::MarkerWithCovarianceArray markers;
  try {
    markers.header.frame_id = root["frame_id"].as<std::string>();

    const YAML::Node & list = root["markers"];
    if (!list || !list.IsSequence()) {
      throw std::runtime_error("no 'markers' list");
    }

    // default covariance for all markers (optional, zero if missing)
    std::array<double, 36> default_cov{};
    if (root["covariance"]) {
      default_cov = read_covariance(root["covariance"]);
    }

    std::set<int> ids;
    for (const auto & entry : list) {
      const int id = entry["id"].as<int>();
      if (!ids.insert(id).second) {
        throw std::runtime_error("marker id " + std::to_string(id) + " is defined twice");
      }

      marker_msgs::msg::MarkerWithCovariance m;
      m.marker.ids.push_back(id);
      m.marker.ids_confidence.push_back(1.0);
      m.marker.pose.position.x = entry["x"].as<double>();
      m.marker.pose.position.y = entry["y"].as<double>();
      m.marker.pose.position.z = entry["z"] ? entry["z"].as<double>() : 0.0;

      // roll and pitch are optional (zero if missing), the rotation is R = Rz(yaw) * Ry(pitch) * Rx(roll)
      const double roll = entry["roll"] ? entry["roll"].as<double>() : 0.0;
      const double pitch = entry["pitch"] ? entry["pitch"].as<double>() : 0.0;
      const double yaw = entry["yaw"].as<double>();
      tf2::Quaternion q;
      q.setRPY(roll, pitch, yaw);
      m.marker.pose.orientation.x = q.x();
      m.marker.pose.orientation.y = q.y();
      m.marker.pose.orientation.z = q.z();
      m.marker.pose.orientation.w = q.w();

      // a marker can override the default covariance
      const std::array<double, 36> cov = entry["covariance"] ? read_covariance(entry["covariance"]) : default_cov;
      std::copy(cov.begin(), cov.end(), m.covariance.begin());

      markers.markers.push_back(m);
    }
  } catch (const YAML::Exception & ex) {
    throw std::runtime_error("malformed known markers file [" + path + "]: " + ex.what());
  } catch (const std::runtime_error & ex) {
    throw std::runtime_error("malformed known markers file [" + path + "]: " + ex.what());
  }

  // only replace the current markers once the whole file was read successfully
  markers_ = std::move(markers);
  path_ = path;
}

const marker_msgs::msg::MarkerWithCovariance * MarkersHdl::find(int id) const
{
  for (const auto & m : markers_.markers) {
    if (!m.marker.ids.empty() && m.marker.ids[0] == id) {
      return &m;
    }
  }
  return nullptr;
}
