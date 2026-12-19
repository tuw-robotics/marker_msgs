# marker_msgs

> [!IMPORTANT]
> **This repository is no longer maintained.** For ROS 2, `marker_msgs` moved into the multi-package repository
> [tuw-robotics/tuw_marker](https://github.com/tuw-robotics/tuw_marker).
> Please use and report issues there. The ROS 1 branches stay here unchanged.

ROS message to discribe detected marker and the sensor. The https://github.com/tuw-robotics/marker_rviz_plugin can be used for visualization. 

## Overview

This package holds messages to describe markers with and without ids
detected by a system in a three or two dimensional space. In addition
messages are provided to publish markers with covariance which can be
used to describe a trained or known combination of markers.

![attachment:message_overview.png](doc/message_overview.png)

## Visualization

With the help of the
[tuw-robotics/marker_rviz_plugin](https://github.com/tuw-robotics/marker_rviz_plugin)
the msgs can be visualized in rviz.
