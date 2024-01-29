/*
 * Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#ifndef _IMU_TYPE_ADAPTER
#define _IMU_TYPE_ADAPTER

#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>

#include "sensor_client.h"

namespace qti
{
namespace ros
{
class QtiImu
{
public:
  QtiImu& operator=(const QtiImu& other)
  {
    if (this != &other) {
      memcpy(sensor_ptr, other.sensor_ptr, sizeof(sensors_event_t) * 2);
    }
    return *this;
  }

  explicit QtiImu(std::unique_ptr<sensor_msgs::msg::Imu> shared_sensor_msgs_imu);

  explicit QtiImu(std::shared_ptr<sensor_msgs::msg::Imu> shared_sensor_msgs_imu);

  explicit QtiImu(const sensor_msgs::msg::Imu& sensor_msgs_imu);

  QtiImu(const sensors_event_t& accel_event, const sensors_event_t& gyro_event);

  QtiImu(){};

  std_msgs::msg::Header header;
  sensors_event_t sensor_ptr[2];
};
}  // namespace ros
}  // namespace qti

template <>
struct rclcpp::TypeAdapter<qti::ros::QtiImu, sensor_msgs::msg::Imu>
{
  using is_specialized = std::true_type;
  using custom_type = qti::ros::QtiImu;
  using ros_message_type = sensor_msgs::msg::Imu;

  static void convert_to_ros_message(const custom_type& source, ros_message_type& destination)
  {
    destination.header = source.header;
    destination.linear_acceleration.x = source.sensor_ptr[0].acceleration.x;
    destination.linear_acceleration.y = source.sensor_ptr[0].acceleration.y;
    destination.linear_acceleration.z = source.sensor_ptr[0].acceleration.z;
    destination.angular_velocity.x = source.sensor_ptr[1].gyro.x;
    destination.angular_velocity.y = source.sensor_ptr[1].gyro.y;
    destination.angular_velocity.z = source.sensor_ptr[1].gyro.z;
  }

  static void convert_to_custom(const ros_message_type& source, custom_type& destination)
  {
    destination = qti::ros::QtiImu(source);
  }
};

RCLCPP_USING_CUSTOM_TYPE_AS_ROS_MESSAGE_TYPE(qti::ros::QtiImu, sensor_msgs::msg::Imu);
#endif
