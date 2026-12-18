"""Publish the markers of a markers.yml file on <namespace>/marker/map.

  ros2 launch marker_server marker_map.launch.py
  ros2 launch marker_server marker_map.launch.py namespace:=p1a use_sim_time:=true
  ros2 launch marker_server marker_map.launch.py markers_file:=/path/to/markers.yml
"""

import os

from ament_index_python.packages import get_package_share_path
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():
    share = get_package_share_path('marker_server')
    return LaunchDescription([
        DeclareLaunchArgument('namespace', default_value='', description='namespace of the node and its topic'),
        DeclareLaunchArgument('markers_file', default_value=os.path.join(share, 'config', 'marker_server', 'playground-180x300.yml'),
                              description='yaml file with the marker poses'),
        DeclareLaunchArgument('publish_period', default_value='1.0', description='[s] time between two messages'),
        DeclareLaunchArgument('use_sim_time', default_value='false', description='use the simulation / bag time'),
        Node(
            package='marker_server',
            executable='marker_server',
            namespace=LaunchConfiguration('namespace'),
            output='screen',
            parameters=[{
                'markers_file': LaunchConfiguration('markers_file'),
                'publish_period': ParameterValue(LaunchConfiguration('publish_period'), value_type=float),
                'use_sim_time': ParameterValue(LaunchConfiguration('use_sim_time'), value_type=bool),
            }]),
    ])
