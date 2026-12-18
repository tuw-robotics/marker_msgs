cmake_minimum_required(VERSION 3.28)
project(marker_server)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(marker_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(tf2 REQUIRED)
find_package(yaml_cpp_vendor REQUIRED)
find_package(yaml-cpp REQUIRED)

# library with the known (landmark) marker handling, used e.g. by tuw_selfloc_ekf2d
add_library(markers_hdl SHARED
  src/markers_hdl.cpp
)
target_include_directories(markers_hdl PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
)
# marker_msgs is part of the interface (header), tf2 and yaml-cpp are only used inside
target_link_libraries(markers_hdl
  PUBLIC
    ${marker_msgs_TARGETS}
  PRIVATE
    tf2::tf2
    yaml-cpp::yaml-cpp
)

# composable node publishing the markers of a markers.yml file on marker/map,
# also as executable: ros2 run marker_server marker_server
add_library(marker_map_node SHARED
  src/marker_map_node.cpp
)
target_link_libraries(marker_map_node PUBLIC
  markers_hdl
  rclcpp::rclcpp
  rclcpp_components::component
  ament_index_cpp::ament_index_cpp
)
rclcpp_components_register_node(marker_map_node PLUGIN "marker_server::MarkerMapNode" EXECUTABLE marker_server)

install(DIRECTORY include/
  DESTINATION include/${PROJECT_NAME}
)

install(DIRECTORY config launch
  DESTINATION share/${PROJECT_NAME}
)

install(TARGETS markers_hdl marker_map_node
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# find_package(marker_server) gives the target marker_server::markers_hdl
ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)
ament_export_dependencies(marker_msgs)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
