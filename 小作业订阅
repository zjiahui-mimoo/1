#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class DingYueNode : public rclcpp::Node
{
public:
    DingYueNode() : Node("ding_yue_node"), count_(0)
    {
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "/yyds",
            10,
            std::bind(&DingYueNode::hui_diao, this, std::placeholders::_1));
    }

private:
    void hui_diao(const std_msgs::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "收到消息：%s，累计：%d", msg->data.c_str(), count_);
        count_++;
    }

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    int count_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DingYueNode>());
    rclcpp::shutdown();
    return 0;
}
