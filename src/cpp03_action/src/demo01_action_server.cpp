#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces_demo/action/progress.hpp"
using base_interfaces_demo::action::Progress;
using std::placeholders::_1;
using std::placeholders::_2;
class ActionService : public rclcpp::Node
{
public:
    ActionService() : Node("action_server")
    {
        // rclcpp_action::Server<ActionT>::SharedPtr create_server<ActionT, NodeT>(NodeT node, const std::string &name, rclcpp_action::Server<ActionT>::GoalCallback handle_goal, rclcpp_action::Server<ActionT>::CancelCallback handle_cancel, rclcpp_action::Server<ActionT>::AcceptedCallback handle_accepted, const rcl_action_server_options_t &options = rcl_action_server_get_default_options(), rclcpp::CallbackGroup::SharedPtr group = nullptr)
        server_ = rclcpp_action::create_server<Progress>(
            this,
            "get_sum_action",
            std::bind(&ActionService::handle_goal, this, _1, _2),
            std::bind(&ActionService::handle_cancel, this, _1),
            std::bind(&ActionService::handle_accepted, this, _1));
        RCLCPP_INFO(this->get_logger(), "cpp_Progress动作服务端建立!");
    }

    // using GoalCallback = std::function<GoalResponse(const GoalUUID &, std::shared_ptr<const typename ActionT::Goal>)>;
    rclcpp_action::GoalResponse handle_goal(const rclcpp_action::GoalUUID &uuid, std::shared_ptr<const Progress::Goal> ptr)
    {
        (void)uuid;
        // 业务逻辑：判断客户端提交数字是否大于1
        if (ptr->num <= 1)
        {
            RCLCPP_INFO(this->get_logger(), "提交的目标值必须大于1！");
            return rclcpp_action::GoalResponse::REJECT;
        }
        else
        {
            RCLCPP_INFO(this->get_logger(), "提交的目标值合法！");
            return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
        }
    }
    // using CancelCallback = std::function<CancelResponse(std::shared_ptr<ServerGoalHandle<ActionT>>)>;
    rclcpp_action::CancelResponse handle_cancel(std::shared_ptr<rclcpp_action::ServerGoalHandle<Progress>> ptr)
    {
        (void)ptr;
        RCLCPP_INFO(this->get_logger(), "收到取消请求！");
        return rclcpp_action::CancelResponse::ACCEPT;
    }
    // using AcceptedCallback = std::function<void (std::shared_ptr<ServerGoalHandle<ActionT>>)>;
    // 生成连续反馈和最终响应
    void handle_accepted(std::shared_ptr<rclcpp_action::ServerGoalHandle<Progress>> ptr)
    {
        // 新建子线程，处理耗时间的反馈
        std::thread(std::bind(&ActionService::execute, this, ptr)).detach();
    }

private:
    rclcpp_action::Server<Progress>::SharedPtr server_;
    void execute(std::shared_ptr<rclcpp_action::ServerGoalHandle<Progress>> ptr)
    {
        // 生成连续反馈，返回给客户端
        int num = ptr->get_goal()->num;
        int sum = 0;
        auto feedback_msg = std::make_shared<Progress::Feedback>();
        rclcpp::Rate rate(1.0);
        for (int i = 1; i <= num; i++)
        {
            sum += i;
            feedback_msg->progress = i / (double)num;
            ptr->publish_feedback(feedback_msg);
            RCLCPP_INFO(this->get_logger(), "当前进度%.2f", feedback_msg->progress);
            // 判断是否取消
            if (ptr->is_canceling())
            {
                auto result = std::make_shared<Progress::Result>();
                result->sum = sum;
                ptr->canceled(result);
                RCLCPP_INFO(this->get_logger(), "任务取消");
                return;
            }
            rate.sleep();
        }
        // 生成最终响应结果
        if (rclcpp::ok())
        {
            auto result = std::make_shared<Progress::Result>();
            result->sum = sum;
            ptr->succeed(result);
            RCLCPP_INFO(this->get_logger(), "最终结果%d", result->sum);
        }
    }
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto action_server = std::make_shared<ActionService>();
    rclcpp::spin(action_server);
    rclcpp::shutdown();
    return 0;
}