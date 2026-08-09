#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces_demo/action/progress.hpp"
using base_interfaces_demo::action::Progress;
using namespace std::chrono_literals;
using std::placeholders::_1;
using std::placeholders::_2;
class ActionClient : public rclcpp::Node
{
public:
    ActionClient() : Node("action_client")
    {
        /*
       create_client(
         NodeT node,
         const std::string & name,
         rclcpp::CallbackGroup::SharedPtr group = nullptr,
         const rcl_action_client_options_t & options = rcl_action_client_get_default_options())
       */
        client_ = rclcpp_action::create_client<Progress>(this, "get_sum_action");
        RCLCPP_INFO(this->get_logger(), "cpp动作客户端已经创建！");
    }
    void send_goal(int num)
    {
        // 确保连接到服务端
        if (!client_->wait_for_action_server(10s))
        {
            RCLCPP_ERROR(this->get_logger(), "连接失败");
            return;
        }
        RCLCPP_INFO(this->get_logger(), "成功连接到动作服务端");
        // 发送请求
        /*
        async_send_goal(const Goal & goal,
                        const SendGoalOptions & options = SendGoalOptions())
        */
        auto goal = Progress::Goal();
        goal.num = num;
        auto options = rclcpp_action::Client<Progress>::SendGoalOptions();
        options.goal_response_callback = std::bind(&ActionClient::goal_response_callback, this, _1);
        options.feedback_callback = std::bind(&ActionClient::feedback_callback, this, _1, _2);
        options.result_callback = std::bind(&ActionClient::result_callback, this,_1);
        auto future = client_->async_send_goal(goal, options);
    }

private:
    rclcpp_action::Client<Progress>::SharedPtr client_;
    /*
        using GoalHandle = ClientGoalHandle<ActionT>;
        using WrappedResult = typename GoalHandle::WrappedResult;
        using GoalResponseCallback = std::function<void (typename GoalHandle::SharedPtr)>;
        using FeedbackCallback = typename GoalHandle::FeedbackCallback;
        using ResultCallback = typename GoalHandle::ResultCallback;
    */
    void goal_response_callback(rclcpp_action::ClientGoalHandle<Progress>::SharedPtr ptr)
    {
        if(!ptr)
        {
            RCLCPP_WARN(this->get_logger(),"请求被服务端拒绝！");
        }
        else
        {
            RCLCPP_INFO(this->get_logger(),"正在处理中！");
        }
    }
    /*
      using FeedbackCallback =
     std::function<void (
         typename ClientGoalHandle<ActionT>::SharedPtr,
         const std::shared_ptr<const Feedback>)>;*/
    void feedback_callback(rclcpp_action::ClientGoalHandle<Progress>::SharedPtr ptr, const std::shared_ptr<const Progress::Feedback> feedback)
    {
        (void)ptr;
        double progress=feedback->progress;
        RCLCPP_INFO(this->get_logger(),"当前进度：%.2f",progress);
    }
    // using ResultCallback = std::function<void (const WrappedResult & result)>;
    void result_callback(const rclcpp_action::ClientGoalHandle<Progress>::WrappedResult &result)
    {
        //通过状态码判断结果状态
        if(result.code==rclcpp_action::ResultCode::SUCCEEDED)
        {
            RCLCPP_INFO(this->get_logger(),"最终结果：%d",result.result->sum);
        }
        else if(result.code==rclcpp_action::ResultCode::ABORTED)
        {
            RCLCPP_INFO(this->get_logger(),"被中断");
        }
        else if(result.code==rclcpp_action::ResultCode::CANCELED)
        {
            RCLCPP_INFO(this->get_logger(),"被取消");
        }
        else if(result.code==rclcpp_action::ResultCode::UNKNOWN)
        {
            RCLCPP_INFO(this->get_logger(),"未知异常");
        }
    }
};
int main(int argc, char **argv)
{
    if (argc != 2)
    {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "请提交一个整形数据！");
        return 0;
    }
    rclcpp::init(argc, argv);
    auto client = std::make_shared<ActionClient>();
    client->send_goal(atoi(argv[1]));
    rclcpp::spin(client);
    rclcpp::shutdown();
    return 0;
}