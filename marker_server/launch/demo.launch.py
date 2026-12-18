"""Demo: publish a marker map and show it in RViz2.

  ros2 launch marker_server demo.launch.py
  ros2 launch marker_server demo.launch.py markers_file:=/path/to/markers.yml
"""

import os

from ament_index_python.packages import get_package_share_path
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    share = get_package_share_path('marker_server')
    default_markers = os.path.join(share, 'config', 'marker_server', 'playground-180x300.yml')
    default_rviz = os.path.join(share, 'config', 'rviz', 'demo.rviz')
    return LaunchDescription([
        DeclareLaunchArgument(
            'markers_file', default_value=default_markers,
            description='yaml file with the marker poses'),
        DeclareLaunchArgument(
            'rviz_config', default_value=default_rviz,
            description='rviz2 config file'),
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(os.path.join(share, 'launch', 'marker_map.launch.py')),
            launch_arguments={'markers_file': LaunchConfiguration('markers_file')}.items()),
        Node(
            package='rviz2',
            executable='rviz2',
            arguments=['-d', LaunchConfiguration('rviz_config')],
            output='screen'),
    ])
