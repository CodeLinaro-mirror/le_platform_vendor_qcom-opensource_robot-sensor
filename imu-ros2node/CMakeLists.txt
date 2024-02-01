cmake_minimum_required(VERSION 3.8.2)

project(imu-ros2node
        LANGUAGES C CXX)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories (./include)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(rclcpp_components REQUIRED)

add_executable(imu-ros2node src/imu_node_run.cpp)
add_executable(imu-ros2test src/imu_node_test.cpp)

add_library(imu_component SHARED
  src/imu_node_component.cpp
  src/imu_type_adapter.cpp)

add_library(imu_test_component SHARED
  src/imu_node_test.cpp)

rclcpp_components_register_nodes(imu_component "qti::ros::ImuNode")
rclcpp_components_register_nodes(imu_test_component "qti::ros::IMUListener")

ament_target_dependencies(imu-ros2node
  rclcpp
)

target_link_libraries(imu-ros2node
  imu_component
)

target_link_libraries(imu-ros2test
  imu_component
)

target_link_libraries(imu_test_component
  imu_component
)

ament_target_dependencies(imu_test_component
  rclcpp
  rclcpp_components
  sensor_msgs
)

target_link_libraries(imu_component
  sensor_client
)

ament_target_dependencies(imu_component
  rclcpp
  rclcpp_components
  sensor_msgs
)

install(TARGETS
  imu_component
  imu_test_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(TARGETS imu-ros2node
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

install(TARGETS imu-ros2test
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

ament_package()
