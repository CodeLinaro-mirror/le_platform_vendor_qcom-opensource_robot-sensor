/*
 * Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#ifndef _IMU_NODE_COMPONENT_H
#define _IMU_NODE_COMPONENT_H

#include <qrb_ros_imu/imu_type_adapter.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <thread>

#include "rclcpp/rclcpp.hpp"
#include "sensor_client.h"

#define TOPIC_NAME "imu"
#define TOPIC_TYPE qti::ros::QtiImu
#define RETRY_MAX 30
#define RETRY_INTERVAL 2  // 2s

namespace qti
{
namespace ros
{
class ImuNode : public rclcpp::Node
{
public:
  bool is_working;
  explicit ImuNode(const rclcpp::NodeOptions& options);
  ~ImuNode();

private:
  bool init();
  void connect_success();
  void retry_connection();
  void publish_msg();
  SensorClient sensor_client_;
  rclcpp::Publisher<TOPIC_TYPE>::SharedPtr publisher_;
  bool debug_ = false;
  bool running_;
  int retry_;
  std::shared_ptr<std::thread> thread_publish_msg_;
  rclcpp::TimerBase::SharedPtr timer_;
};

}  // namespace ros
}  // namespace qti

#endif
