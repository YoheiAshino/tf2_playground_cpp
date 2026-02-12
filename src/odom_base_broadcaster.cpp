#include <chrono>
#include <cmath>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "geometry_msgs/msg/transform_stamped.hpp"

using namespace std::chrono_literals;

class OdomBaseBroadcaster : public rclcpp::Node
{
public:
  OdomBaseBroadcaster()
  : Node("odom_base_broadcaster"), x_(0.0), yaw_(0.0)
  {
    broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);

    // 10Hzで transform を更新
    timer_ = this->create_wall_timer(100ms, std::bind(&OdomBaseBroadcaster::on_timer, this));

    RCLCPP_INFO(this->get_logger(), "Broadcasting dynamic tf: odom -> base_link");
  }

private:
  void on_timer()
  {
    x_ += 0.1;     // 0.1mずつ前進（好みで調整）
    yaw_ += 0.1;   // 0.1radずつ回転（好みで調整）

    geometry_msgs::msg::TransformStamped t;
    t.header.stamp = this->get_clock()->now();
    t.header.frame_id = "odom";
    t.child_frame_id = "base_link";

    // translation
    t.transform.translation.x = x_;
    t.transform.translation.y = 0.0;
    t.transform.translation.z = 0.0;

    // yaw -> quaternion (rotation around Z)
    const double half = yaw_ * 0.5;
    t.transform.rotation.x = 0.0;
    t.transform.rotation.y = 0.0;
    t.transform.rotation.z = std::sin(half);
    t.transform.rotation.w = std::cos(half);

    broadcaster_->sendTransform(t);

    RCLCPP_INFO(this->get_logger(), "x=%.2f yaw=%.2f(rad)", x_, yaw_);
  }

  double x_;
  double yaw_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<OdomBaseBroadcaster>());
  rclcpp::shutdown();
  return 0;
}