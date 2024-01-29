/*
 * Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#include "sensor_msgs/msg/imu.hpp"

#include <iostream>
#include <rclcpp/rclcpp.hpp>
#include <string>

#include "qrb_ros_imu/imu_type_adapter.hpp"

namespace qti
{
namespace ros
{
class IMUListener : public rclcpp::Node
{
public:
  explicit IMUListener(const rclcpp::NodeOptions& options) : Node("imu_test", options)
  {
    auto callback = [this](const qti::ros::QtiImu& container) {
      RCLCPP_INFO(this->get_logger(), "receive imu data time: %ld",
                  container.sensor_ptr[0].timestamp);
      RCLCPP_INFO(this->get_logger(), "imu accel data x: %f, y: %f, z:%f",
                  container.sensor_ptr[0].acceleration.x, container.sensor_ptr[0].acceleration.y,
                  container.sensor_ptr[0].acceleration.z);
      RCLCPP_INFO(this->get_logger(), "imu gyro data x: %f, y: %f, z:%f",
                  container.sensor_ptr[1].gyro.x, container.sensor_ptr[1].gyro.y,
                  container.sensor_ptr[1].gyro.z);
      long time_nanosec = (get_clock()->now()).nanoseconds();
      RCLCPP_INFO(this->get_logger(), "receive imu data latency: %ld ns",
                  time_nanosec - container.sensor_ptr[0].timestamp);
    };
    RCLCPP_INFO(this->get_logger(), "Subscribing to topic: imu");
    rclcpp::SubscriptionOptions sub_options;
    sub_options.use_intra_process_comm = rclcpp::IntraProcessSetting::Enable;

    sub_ = create_subscription<qti::ros::QtiImu>("imu", 40, callback, sub_options);
  }

private:
  rclcpp::Subscription<qti::ros::QtiImu>::SharedPtr sub_;
};
}  // namespace ros
}  // namespace qti

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);

  rclcpp::executors::SingleThreadedExecutor exec;
  rclcpp::NodeOptions options;

  auto test_node = std::make_shared<qti::ros::IMUListener>(options);
  exec.add_node(test_node);
  exec.spin();

  rclcpp::shutdown();
  return 0;
}

#include "rclcpp_components/register_node_macro.hpp"

RCLCPP_COMPONENTS_REGISTER_NODE(qti::ros::IMUListener)
