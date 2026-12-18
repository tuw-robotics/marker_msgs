# marker_msgs

ROS 2 repository with messages to describe markers/fiducials and their detections, a server publishing a map of known markers, and an RViz2 plugin to visualize them.

| Package | Description |
|---|---|
| [marker_msgs](marker_msgs) | ROS 2 interfaces (`.msg`) for marker/fiducial detections and marker maps with covariances |
| [marker_server](marker_server) | Library and node that load known (landmark) markers from a YAML file and publish them as `MarkerWithCovarianceArray` on `marker/map` |
| [marker_rviz_plugin](marker_rviz_plugin) | RViz2 displays for `MarkerDetection`, `MarkerWithCovarianceStamped` and `MarkerWithCovarianceArray` |

## Build

```bash
cd ~/ros2_ws/src
git clone -b ros2 https://github.com/tuw-robotics/marker_msgs.git
cd ~/ros2_ws
rosdep install --from-paths src --ignore-src -y
colcon build --packages-up-to marker_server marker_rviz_plugin
```

## Demo

```bash
ros2 run marker_rviz_plugin send_demo_msgs.py
rviz2 -d $(ros2 pkg prefix marker_rviz_plugin)/share/marker_rviz_plugin/config/rviz/demo.rviz
```

![RViz2 demo](marker_rviz_plugin/res/screenshot_rviz.jpg)

Publish a marker map from a YAML file (see [marker_server](marker_server/README.md) for the file format):

```bash
ros2 launch marker_server marker_map.launch.py markers_file:=/path/to/markers.yml
```

## License

- `marker_msgs` and `marker_rviz_plugin`: BSD-2-Clause, see [LICENSE](LICENSE).
- `marker_server`: BSD-3-Clause, see [marker_server/LICENSE](marker_server/LICENSE).
