cmake_minimum_required(VERSION 3.16)
project(marker_rviz_plugin)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(marker_msgs REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rviz_common REQUIRED)
find_package(rviz_ogre_vendor REQUIRED)
find_package(rviz_rendering REQUIRED)

# use the Qt version rviz_common was built with
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
  set(QT_WIDGETS Qt6::Widgets)
else()
  find_package(Qt5 REQUIRED COMPONENTS Widgets)
  set(QT_WIDGETS Qt5::Widgets)
endif()

# Qt's moc is needed for the signal/slot connections of the displays
set(CMAKE_AUTOMOC ON)
add_definitions(-DQT_NO_KEYWORDS)

add_library(${PROJECT_NAME} SHARED
  # headers with Q_OBJECT are listed so that AUTOMOC finds them
  include/marker_detection/marker_detection_display.h
  include/marker_with_covariance/marker_with_covariance_display.h
  include/marker_with_covariance_array/marker_with_covariance_array_display.h
  src/ogre_visuals/marker.cpp
  src/ogre_visuals/marker_with_covariance.cpp
  src/marker_detection/marker_detection_display.cpp
  src/marker_detection/marker_detection_visual.cpp
  src/marker_with_covariance/marker_with_covariance_display.cpp
  src/marker_with_covariance/marker_with_covariance_visual.cpp
  src/marker_with_covariance_array/marker_with_covariance_array_display.cpp
  src/marker_with_covariance_array/marker_with_covariance_array_visual.cpp
)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)
target_include_directories(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(${PROJECT_NAME} PRIVATE
  ament_index_cpp::ament_index_cpp
  ${marker_msgs_TARGETS}
  pluginlib::pluginlib
  rviz_common::rviz_common
  rviz_ogre_vendor::OgreMain
  rviz_rendering::rviz_rendering
  ${QT_WIDGETS}
)

pluginlib_export_plugin_description_file(rviz_common plugin_description.xml)

install(TARGETS ${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# rviz2 looks for the display icons in share/<package>/icons/classes/<class name>.png
install(DIRECTORY icons media config
  DESTINATION share/${PROJECT_NAME}
)

install(PROGRAMS scripts/send_demo_msgs.py
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
