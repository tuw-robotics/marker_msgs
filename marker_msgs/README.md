# marker_msgs
ROS message to discribe detected marker and the sensor. The [marker_rviz_plugin](../marker_rviz_plugin) package in this repository can be used for visualization. 

## Overview

This package holds messages to describe markers with and without ids
detected by a system in a three or two dimensional space. In addition
messages are provided to publish markers with covariance which can be
used to describe a trained or known combination of markers.

![attachment:message_overview.png](doc/message_overview.png)

## Visualization

With the help of the
[marker_rviz_plugin](../marker_rviz_plugin) package
the msgs can be visualized in rviz.
