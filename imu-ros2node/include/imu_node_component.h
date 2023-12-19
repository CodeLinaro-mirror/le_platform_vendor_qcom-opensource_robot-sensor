/*
 * Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#ifndef _IMU_NODE_COMPONENT_H
#define _IMU_NODE_COMPONENT_H

#include "rclcpp/rclcpp.hpp"
#include "sensor_client.h"
#include <thread>
#include <sensor_msgs/msg/imu.hpp>
#include <imu_type_adapter.h>

RCLCPP_USING_CUSTOM_TYPE_AS_ROS_MESSAGE_TYPE(
  qti::ros::QtiImu,
  sensor_msgs::msg::Imu);

namespace qti
{
namespace ros
{

class ImuNode: public rclcpp::Node
{
public:
  bool is_working;
  explicit ImuNode(const rclcpp::NodeOptions & options);
  ~ImuNode();
private:
  bool init();
  void connect_success();
  void retry_connection();
  void publish_msg();
  SensorClient sensor_client_;
  rclcpp::Publisher<qti::ros::QtiImu>::SharedPtr publisher_;
  bool debug_ = false;
  bool running_;
  int retry_;
  std::shared_ptr<std::thread> thread_publish_msg_;
  rclcpp::TimerBase::SharedPtr timer_;
};

}
}

#endif
