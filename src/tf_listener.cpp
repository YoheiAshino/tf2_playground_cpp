#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/exceptions.h"

using namespace std::chrono_literals;

class TfListenerNode : public rclcpp::Node
{
public:
  TfListenerNode()
  : Node("tf_listener_node"),
    buffer_(this->get_clock()),
    listener_(buffer_)
  {
    timer_ = this->create_wall_timer(500ms, std::bind(&TfListenerNode::on_timer, this));
    RCLCPP_INFO(this->get_logger(), "tf listener started (lookup map -> base_link)");
  }

private:
  void on_timer()
  {
    try {

      // 過去の transform を取得（past_time = latest - 20.0s）
      rclcpp::Time past_time = this->get_clock()->now() - rclcpp::Duration::from_seconds(20.0);
      geometry_msgs::msg::TransformStamped t =
        buffer_.lookupTransform("map", "base_link", past_time);

      // 最新の transform を取得（TimePointZero = latest）
      //geometry_msgs::msg::TransformStamped t =
      //  buffer_.lookupTransform("map", "base_link", tf2::TimePointZero);

      const auto & tr = t.transform.translation;
      const auto & rot = t.transform.rotation;

      RCLCPP_INFO(
        this->get_logger(),
        "map->base_link: trans(%.2f, %.2f, %.2f) rot(%.3f, %.3f, %.3f, %.3f)",
        tr.x, tr.y, tr.z, rot.x, rot.y, rot.z, rot.w);

    } catch (const tf2::TransformException & ex) {
      RCLCPP_WARN(this->get_logger(), "lookupTransform failed: %s", ex.what());
    }
  }

  tf2_ros::Buffer buffer_;
  tf2_ros::TransformListener listener_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TfListenerNode>());
  rclcpp::shutdown();
  return 0;
}
