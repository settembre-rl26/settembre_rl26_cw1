#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "rl26_cw_1_interfaces/msg/robot_state.hpp"

class RobotStateSubscriber : public rclcpp::Node
{
public:
  RobotStateSubscriber()
  : Node("robot_state_subscriber")
  {
   // Declare parameter with default value true
   this->declare_parameter<bool>("print_received", true);

   // Create subscription
   subscription_ =
     this->create_subscription<rl26_cw_1_interfaces::msg::RobotState>(
       "robot_state",
       10,
       std::bind(
         &RobotStateSubscriber::topic_callback,
         this,
         std::placeholders::_1));

   RCLCPP_INFO(
     this->get_logger(),
     "Subscriber started. print_received: %s",
     this->get_parameter("print_received").as_bool() ? "true" : "false");
}

private:
  void topic_callback(
    const rl26_cw_1_interfaces::msg::RobotState::SharedPtr msg) const
  {
    bool print_received =
      this->get_parameter("print_received").as_bool();
    if (print_received)
    {
      RCLCPP_INFO(
        this->get_logger(),
        "Received: x=%.2f, y=%.2f, velocity=%.2f, status=%s",
        msg->x,
        msg->y,
        msg->velocity,
        msg->status.c_str());
   }
}
  rclcpp::Subscription<
    rl26_cw_1_interfaces::msg::RobotState>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);

  rclcpp::spin(std::make_shared<RobotStateSubscriber>());

  rclcpp::shutdown();

  return 0;
}
