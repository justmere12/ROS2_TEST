#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"


class HelloSubscriber : public rclcpp::Node {
public:
    HelloSubscriber() : Node("hello_subscriber")
    {
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "hello", 10, [this](const std_msgs::msg::String::SharedPtr msg) {
                RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
            }
        );

        RCLCPP_INFO(this->get_logger(), "Hello Subscriber started!");
    }
private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<HelloSubscriber>());
    rclcpp::shutdown();
    return 0;
}