#!/usr/bin/env python3
"""Publishes demo messages for the marker_rviz_plugin displays.

Topics:
  marker_detection  marker_msgs/MarkerDetection             (frame base_link)
  marker_with_cov   marker_msgs/MarkerWithCovarianceStamped (frame base_link)
  marker_cov_array  marker_msgs/MarkerWithCovarianceArray   (frame map)
and the tf map -> base_link.

  ros2 run marker_rviz_plugin send_demo_msgs.py
  rviz2 -d $(ros2 pkg prefix marker_rviz_plugin)/share/marker_rviz_plugin/rviz/demo_config.rviz
"""

from math import cos, pi, sin

import rclpy
from geometry_msgs.msg import Pose, Quaternion, TransformStamped
from marker_msgs.msg import (Marker, MarkerDetection, MarkerWithCovariance,
                             MarkerWithCovarianceArray, MarkerWithCovarianceStamped)
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from tf2_ros import TransformBroadcaster


def quaternion_from_euler(roll, pitch, yaw):
    cr, sr = cos(roll / 2), sin(roll / 2)
    cp, sp = cos(pitch / 2), sin(pitch / 2)
    cy, sy = cos(yaw / 2), sin(yaw / 2)
    return Quaternion(x=sr * cp * cy - cr * sp * sy,
                      y=cr * sp * cy + sr * cp * sy,
                      z=cr * cp * sy - sr * sp * cy,
                      w=cr * cp * cy + sr * sp * sy)


def make_marker(marker_id, x, y, z, orientation):
    marker = Marker()
    marker.ids = [marker_id]
    marker.ids_confidence = [1.0]
    marker.pose = Pose()
    marker.pose.position.x = x
    marker.pose.position.y = y
    marker.pose.position.z = z
    marker.pose.orientation = orientation
    return marker


def make_marker_with_cov(marker_id, x, y, yaw, covariance):
    m = MarkerWithCovariance()
    m.marker = make_marker(marker_id, x, y, 0.0, quaternion_from_euler(0.0, 0.0, yaw))
    m.covariance = covariance
    return m


# row-major 6x6: x, y, z, rotation about X, rotation about Y, rotation about Z
COV_SINGLE = [
    0.011241161991539792, -0.011615365449532622, 0.0, 0.0, 0.0, -0.002759911553295745,
    -0.011615365449532622, 0.01903682230368378, 0.0, 0.0, 0.0, 0.00390837573140233,
    0.0, 0.0, 0.00203078279, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.00203078279, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.00203078279, 0.0,
    -0.002759911553295745, 0.00390837573140233, 0.0, 0.0, 0.0, 0.01827704518]


def diag_cov(sxx, syy, syaw):
    c = [0.0] * 36
    c[0], c[7], c[35] = sxx, syy, syaw
    return c


class DemoPublisher(Node):

    def __init__(self):
        super().__init__('send_demo_msgs')
        self.pub_detection = self.create_publisher(MarkerDetection, 'marker_detection', 5)
        self.pub_cov = self.create_publisher(MarkerWithCovarianceStamped, 'marker_with_cov', 5)
        self.pub_cov_array = self.create_publisher(MarkerWithCovarianceArray, 'marker_cov_array', 5)
        self.tf_broadcaster = TransformBroadcaster(self)
        self.angle = 0.0
        self.timer = self.create_timer(0.01, self.on_timer)

    def on_timer(self):
        stamp = self.get_clock().now().to_msg()

        # tf map -> base_link
        tf = TransformStamped()
        tf.header.stamp = stamp
        tf.header.frame_id = 'map'
        tf.child_frame_id = 'base_link'
        tf.transform.translation.x = 1.0
        tf.transform.rotation = quaternion_from_euler(0.0, 0.0, 0.3)
        self.tf_broadcaster.sendTransform(tf)

        # MarkerDetection
        detection = MarkerDetection()
        detection.header.frame_id = 'base_link'
        detection.header.stamp = stamp
        detection.type = 'bch'
        detection.markers.append(make_marker(
            1, 4.5, 4.0, 0.0,
            quaternion_from_euler(pi / 2, pi / 3, cos(10 * self.angle))))
        self.pub_detection.publish(detection)

        # MarkerWithCovarianceStamped
        cov = MarkerWithCovarianceStamped()
        cov.header.frame_id = 'base_link'
        cov.header.stamp = stamp
        cov.marker = make_marker_with_cov(2, 6.03287422834, 4.93379116194, 0.3372, COV_SINGLE)
        self.pub_cov.publish(cov)

        # MarkerWithCovarianceArray
        array = MarkerWithCovarianceArray()
        array.header.frame_id = 'map'
        array.header.stamp = stamp
        array.markers = [
            make_marker_with_cov(3, 3.0, 2.0, 1.3953, diag_cov(0.01, 0.004, 0.05)),
            make_marker_with_cov(4, -3.0, 2.0, 0.0, diag_cov(0.002, 0.02, 0.01)),
            make_marker_with_cov(5, 0.0, -1.0, -0.002, diag_cov(0.03, 0.03, 0.2)),
        ]
        self.pub_cov_array.publish(array)

        self.angle += 0.0005


def main():
    rclpy.init()
    node = DemoPublisher()
    try:
        rclpy.spin(node)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == '__main__':
    main()
