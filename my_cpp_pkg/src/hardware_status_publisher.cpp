#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/msg/hardware_status.hpp"

using namespace std::chrono_literals;

class HardwareStatusPublisherNode : public rclcpp::Node
{
public:
    HardwareStatusPublisherNode() : Node("hardware_status_publisher")
    {
        hw_status_pub_ = this->create_publisher<my_robot_interfaces::msg::HardwareStatus>(
            "hardware_status", 10);
        timer_ = this->create_wall_timer(1s,
            std::bind(&HardwareStatusPublisherNode::HardwareStatusPublisher, this));
        RCLCPP_INFO(this->get_logger(), "Hardware Status Publisher has been started.");
    }
private:
    void HardwareStatusPublisher()
    {
        auto msg = my_robot_interfaces::msg::HardwareStatus();
        msg.temperature = 54.3;
        msg.are_motors_ready = false;
        msg.debug_message = "Motors are hot!";
        hw_status_pub_->publish(msg);
    }

    rclcpp::Publisher<my_robot_interfaces::msg::HardwareStatus>::SharedPtr hw_status_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<HardwareStatusPublisherNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}