#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rl26_cw_1_interfaces/msg/robot_state.hpp"

using namespace std::chrono_literals;

class RobotStatePublisher : public rclcpp::Node
{
public:
RobotStatePublisher()
: Node("robot_state_publisher"), count_(0)
{
  // Declare a parameter with default frequency of 1 Hz
  this->declare_parameter<double>("publish_frequency", 1.0);

  // Retrieve the parameter value
  double frequency = this->get_parameter("publish_frequency").as_double();

  // Validate the frequency
  if (frequency <= 0.0) {
    RCLCPP_WARN(
      this->get_logger(),
      "Invalid frequency. Using default value of 1 Hz");
    frequency = 1.0;
  }

  // Create publisher
  publisher_ =
    this->create_publisher<rl26_cw_1_interfaces::msg::RobotState>(
      "robot_state", 10);

  // Compute timer period
  auto period = std::chrono::duration<double>(1.0 / frequency);

  // Create timer
  timer_ = this->create_wall_timer(
    period,
    std::bind(&RobotStatePublisher::timer_callback, this));

  RCLCPP_INFO(
    this->get_logger(),
    "Publishing frequency: %.2f Hz", frequency);
}

private:
  void timer_callback()
  {
    auto message = rl26_cw_1_interfaces::msg::RobotState();

    message.x = 0.1 * count_;
    message.y = 0.2 * count_;
    message.velocity = 0.5;
    message.status = "MOVING";

    RCLCPP_INFO(
      this->get_logger(),
      "Publishing: x=%.2f, y=%.2f, velocity=%.2f, status=%s",
      message.x,
      message.y,
      message.velocity,
      message.status.c_str());

    publisher_->publish(message);

    count_++;
  }

  rclcpp::TimerBase::SharedPtr timer_;

  rclcpp::Publisher<
    rl26_cw_1_interfaces::msg::RobotState>::SharedPtr publisher_;

  size_t count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);

  rclcpp::spin(std::make_shared<RobotStatePublisher>());

  rclcpp::shutdown();

  return 0;
}
