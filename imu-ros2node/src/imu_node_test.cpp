/*
 * Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#include "imu_type_adapter.h"
#include "sensor_msgs/msg/imu.hpp"
#include <iostream>
#include <rclcpp/rclcpp.hpp>
#include <string>

RCLCPP_USING_CUSTOM_TYPE_AS_ROS_MESSAGE_TYPE(qti::ros::QtiImu,
                                             sensor_msgs::msg::Imu);

class IMUListener : public rclcpp::Node {
public:
  explicit IMUListener() : Node("imu_test") {
    auto callback = [this](const qti::ros::QtiImu &container) {
      RCLCPP_INFO(this->get_logger(), "receive imu data time: %ld",
                  container.sensor_ptr[0].timestamp);
      RCLCPP_INFO(this->get_logger(), "imu accel data x: %f, y: %f, z:%f",
                  container.sensor_ptr[0].acceleration.x,
                  container.sensor_ptr[0].acceleration.y,
                  container.sensor_ptr[0].acceleration.z);
      RCLCPP_INFO(this->get_logger(), "imu gyro data x: %f, y: %f, z:%f",
                  container.sensor_ptr[1].gyro.x,
                  container.sensor_ptr[1].gyro.y,
                  container.sensor_ptr[1].gyro.z);
      long time_nanosec = (get_clock()->now()).nanoseconds();
      RCLCPP_INFO(this->get_logger(), "receive imu data latency: %ld ns",
                  time_nanosec - container.sensor_ptr[0].timestamp);
    };
    RCLCPP_INFO(this->get_logger(), "Subscribing to topic: imu");
    rclcpp::SubscriptionOptions sub_options;

    sub_ = create_subscription<qti::ros::QtiImu>("imu", 40, callback);
  }

private:
  rclcpp::Subscription<qti::ros::QtiImu>::SharedPtr sub_;
};

int main(int argc, char *argv[]) {

  rclcpp::init(argc, argv);

  auto node = std::make_shared<IMUListener>();
  rclcpp::spin(node);

  rclcpp::shutdown();
  return 0;
}
