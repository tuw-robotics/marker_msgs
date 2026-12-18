# marker_msgs

ROS 2 repository with messages to describe markers/fiducials, their detections, and an RViz2 plugin to visualize them.

| Package | Description |
|---|---|
| [marker_msgs](marker_msgs) | ROS 2 interfaces (`.msg`) for marker/fiducial detections and marker maps with covariances |
| [marker_rviz_plugin](marker_rviz_plugin) | RViz2 displays for `MarkerDetection`, `MarkerWithCovarianceStamped` and `MarkerWithCovarianceArray` |

## Build

```bash
cd ~/ros2_ws/src
git clone -b ros2 https://github.com/tuw-robotics/marker_msgs.git
cd ~/ros2_ws
rosdep install --from-paths src --ignore-src -y
colcon build --packages-up-to marker_rviz_plugin
```

## Demo

```bash
ros2 run marker_rviz_plugin send_demo_msgs.py
rviz2 -d $(ros2 pkg prefix marker_rviz_plugin)/share/marker_rviz_plugin/rviz/demo_config.rviz
```

## License

BSD-2-Clause, see [LICENSE](LICENSE).
