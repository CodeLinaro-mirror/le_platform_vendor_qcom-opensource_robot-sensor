/*
 * Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#include "qrb_ros_imu/imu_type_adapter.hpp"

#include <memory>
#include <sensor_msgs/msg/imu.hpp>

#include "sensor_client.h"

namespace qti
{
namespace ros
{
QtiImu::QtiImu(const sensors_event_t& accel_event, const sensors_event_t& gyro_event)
{
  header.stamp.nanosec = accel_event.timestamp % 1000000000LL;
  header.stamp.sec = accel_event.timestamp / 1000000000LL;
  sensors_event_t* ptr = sensor_ptr;
  *ptr = accel_event;
  *(ptr + 1) = gyro_event;
}

QtiImu::QtiImu(const sensor_msgs::msg::Imu& sensor_msgs_imu)
  : QtiImu(std::make_unique<sensor_msgs::msg::Imu>(sensor_msgs_imu))
{
}

QtiImu::QtiImu(std::unique_ptr<sensor_msgs::msg::Imu> shared_sensor_msgs_imu)
{
  if (shared_sensor_msgs_imu.get() == NULL) {
    throw std::invalid_argument("unique_sensor_msgs_imu cannot be nullptr");
  }
  sensors_event_t* accel = &sensor_ptr[0];
  sensors_event_t* gyro = &sensor_ptr[1];
  header = shared_sensor_msgs_imu->header;
  accel->timestamp = shared_sensor_msgs_imu->header.stamp.nanosec +
                     shared_sensor_msgs_imu->header.stamp.sec * 1000000000LL;
  gyro->timestamp = shared_sensor_msgs_imu->header.stamp.nanosec +
                    shared_sensor_msgs_imu->header.stamp.sec * 1000000000LL;

  accel->acceleration.x = shared_sensor_msgs_imu->linear_acceleration.x;
  accel->acceleration.y = shared_sensor_msgs_imu->linear_acceleration.y;
  accel->acceleration.z = shared_sensor_msgs_imu->linear_acceleration.z;

  gyro->gyro.x = shared_sensor_msgs_imu->angular_velocity.x;
  gyro->gyro.y = shared_sensor_msgs_imu->angular_velocity.y;
  gyro->gyro.z = shared_sensor_msgs_imu->angular_velocity.z;
}

QtiImu::QtiImu(std::shared_ptr<sensor_msgs::msg::Imu> shared_sensor_msgs_imu)
{
  if (shared_sensor_msgs_imu.get() == NULL) {
    throw std::invalid_argument("unique_sensor_msgs_imu cannot be nullptr");
  }
  sensors_event_t* accel = &sensor_ptr[0];
  sensors_event_t* gyro = &sensor_ptr[1];
  header = shared_sensor_msgs_imu->header;
  accel->timestamp = shared_sensor_msgs_imu->header.stamp.nanosec +
                     shared_sensor_msgs_imu->header.stamp.sec * 1000000000LL;
  gyro->timestamp = shared_sensor_msgs_imu->header.stamp.nanosec +
                    shared_sensor_msgs_imu->header.stamp.sec * 1000000000LL;

  accel->acceleration.x = shared_sensor_msgs_imu->linear_acceleration.x;
  accel->acceleration.y = shared_sensor_msgs_imu->linear_acceleration.y;
  accel->acceleration.z = shared_sensor_msgs_imu->linear_acceleration.z;

  gyro->gyro.x = shared_sensor_msgs_imu->angular_velocity.x;
  gyro->gyro.y = shared_sensor_msgs_imu->angular_velocity.y;
  gyro->gyro.z = shared_sensor_msgs_imu->angular_velocity.z;
}
}  // namespace ros
}  // namespace qti