#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "my_interfaces/action/wait_count.hpp"
#include <rclcpp_action/rclcpp_action.hpp>

class DingYueNode : public rclcpp::Node
{
public:
using WaitCount = my_interfaces::action::WaitCount;
using GoalHandleWaitCount = rclcpp_action::ServerGoalHandle<WaitCount>;

DingYueNode() : Node("ding_yue_node")
  {
    subscription_ = this->create_subscription<std_msgs::msg::String>(
"/yyds",
10,

std::bind(&DingYueNode::hui_diao, this, std::placeholders::_1)
    );


    action_server_ = rclcpp_action::create_server<WaitCount>(
this,
"/wait_count",
      // 回调1：判断接受还是拒绝
std::bind(&DingYueNode::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
      // 回调2：收到取消任务的请求
std::bind(&DingYueNode::handle_cancel, this, std::placeholders::_1),
      // 回调3：目标被接收之后执行
std::bind(&DingYueNode::handle_accepted, this, std::placeholders::_1)
    );
  }

private:
  // 订阅回调函数 每收到一条 /yyds 的消息就执行
void hui_diao(const std_msgs::msg::String::SharedPtr msg)
  {
    all_receive_count_++;
    RCLCPP_INFO(this->get_logger(), "helloworld %d", all_receive_count_);

    // 判断：是否存在正在运行的 Action 任务
if (goal_handle_)
    {
      current_count_ += 1;  // 当前收到消息数量 +1

      // 创建反馈消息包，用来发给客户端展示进度
auto feedback = std::make_shared<WaitCount::Feedback>();
      feedback->current_num = current_count_;
      // 把进度反馈发送给 Action 客户端
      goal_handle_->publish_feedback(feedback);

RCLCPP_INFO(this->get_logger(), "当前收到 %d / %d", current_count_, target_num_);

   
if (current_count_ >= target_num_)
      {
auto result = std::make_shared<WaitCount::Result>();
        result->finished = true;
result->actual_receive = current_count_;
goal_handle_->succeed(result); 
goal_handle_.reset();
      }
    }
  }

  // 收到新目标的处理函数
rclcpp_action::GoalResponse handle_goal(
const rclcpp_action::GoalUUID &,
std::shared_ptr<const WaitCount::Goal> goal
  )
  {
if (goal_handle_)
    {
RCLCPP_WARN(this->get_logger(), "已有任务正在进行，拒绝新目标");
return rclcpp_action::GoalResponse::REJECT;
    }
if (goal->target_num <= 0)
    {
RCLCPP_WARN(this->get_logger(), "目标数量必须大于 0");
return rclcpp_action::GoalResponse::REJECT;
    }
    // 请求合法，保存目标数量，并且把当前计数清零
target_num_ = goal->target_num;
current_count_ = 0;
return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  // 收到客户端取消任务的请求
rclcpp_action::CancelResponse handle_cancel(
const std::shared_ptr<GoalHandleWaitCount> goal_handle
  )
  {
RCLCPP_INFO(this->get_logger(), "收到取消请求");
return rclcpp_action::CancelResponse::ACCEPT;
  }

void handle_accepted(const std::shared_ptr<GoalHandleWaitCount> goal_handle)
  {
    goal_handle_ = goal_handle;
  }

rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
rclcpp_action::Server<WaitCount>::SharedPtr action_server_;
std::shared_ptr<GoalHandleWaitCount> goal_handle_; // 保存当前任务句柄

int target_num_ = 0; 
int current_count_ = 0; 
int all_receive_count_ = 0;
};


int main(int argc, char * argv[])
{
rclcpp::init(argc, argv);
rclcpp::spin(std::make_shared<DingYueNode>());
rclcpp::shutdown();
return 0;
}
