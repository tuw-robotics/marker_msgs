#include "marker_server/marker_map_node.hpp"

#include <chrono>

#include "ament_index_cpp/get_package_share_path.hpp"
#include "rclcpp_components/register_node_macro.hpp"

using namespace marker_server;

MarkerMapNode::MarkerMapNode(const rclcpp::NodeOptions & options)
: Node("marker_map", options)
{
  auto startup_only = [](const std::string & description) {
      auto d = rcl_interfaces::msg::ParameterDescriptor{};
      d.description = description + " (startup only)";
      d.read_only = true;
      return d;
    };

  // default: installed copy of config/marker_server/playground-180x300.yml
  const std::string default_markers_file =
    (ament_index_cpp::get_package_share_path("marker_server") / "config" / "marker_server" / "playground-180x300.yml").string();
  const std::string markers_file =
    this->declare_parameter<std::string>("markers_file", default_markers_file, startup_only("path to the yaml file with the marker poses"));
  const double publish_period =
    this->declare_parameter<double>("publish_period", 1.0, startup_only("[s] time between two published marker maps"));
  if (publish_period <= 0.0) {
    throw std::invalid_argument("publish_period must be > 0");
  }

  markers_hdl_.load(markers_file);  // throws std::runtime_error on a bad file
  RCLCPP_INFO(
    this->get_logger(), "%zu markers in frame [%s] loaded from %s",
    markers_hdl_.markers().markers.size(),
    markers_hdl_.markers().header.frame_id.c_str(), markers_file.c_str());

  pub_markers_ = this->create_publisher<marker_msgs::msg::MarkerWithCovarianceArray>("marker/map", 10);
  // ROS timer on the node clock, so it follows the simulation time with use_sim_time
  timer_ = this->create_timer(std::chrono::duration<double>(publish_period), std::bind(&MarkerMapNode::callback_timer, this));

  RCLCPP_INFO(this->get_logger(), "publishing on [%s] every %.2f s", pub_markers_->get_topic_name(), publish_period);
}

void MarkerMapNode::callback_timer()
{
  marker_msgs::msg::MarkerWithCovarianceArray msg = markers_hdl_.markers();
  msg.header.stamp = this->now();
  pub_markers_->publish(msg);
}

RCLCPP_COMPONENTS_REGISTER_NODE(marker_server::MarkerMapNode)
