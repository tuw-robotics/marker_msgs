# marker_rviz_plugin
RViz2 (ROS 2 lyrical) plugins to visualize marker_msgs: MarkerDetection, MarkerWithCovarianceStamped and MarkerWithCovarianceArray.

![RViz2 demo](res/screenshot_rviz.jpg)

```bash
ros2 run marker_rviz_plugin send_demo_msgs.py
rviz2 -d $(ros2 pkg prefix marker_rviz_plugin)/share/marker_rviz_plugin/config/rviz/demo.rviz
```
