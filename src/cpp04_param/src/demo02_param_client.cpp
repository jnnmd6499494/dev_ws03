#include "rclcpp/rclcpp.hpp"
using namespace std::chrono_literals;
class ParamClient : public rclcpp::Node
{
public:
    ParamClient() : Node("param_client_node_cpp")
    {
        RCLCPP_INFO(this->get_logger(), "参数服务客户端已经创建!");
        param_client_ = std::make_shared<rclcpp::SyncParametersClient>(this, "my_param_server_cpp");
    }
    bool connect_server()
    {
        while (!param_client_->wait_for_service(1s))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_INFO(this->get_logger(), "退出...");
                return false;
            }
            RCLCPP_INFO(this->get_logger(), "参数服务连接中...");
        }
        RCLCPP_INFO(this->get_logger(), "参数服务已连接！");
        return true;
    }
    void get_param()
    {
        RCLCPP_INFO(this->get_logger(), "----------查询参数----------");
        //auto car_name = param_client_->get_parameter<std::string>("car_name");
        //auto width = param_client_->get_parameter<double>("width");
        //auto wheel_counts = param_client_->get_parameter<int>("wheel_counts");
        auto kp = param_client_->get_parameter<double>("kp");
        auto ki = param_client_->get_parameter<double>("ki");
        auto kd = param_client_->get_parameter<double>("kd");
        //RCLCPP_INFO(this->get_logger(), "car_name=%s", car_name.c_str());
        //RCLCPP_INFO(this->get_logger(), "width=%.2f", width);
        //RCLCPP_INFO(this->get_logger(), "wheel_counts=%d", wheel_counts);
        RCLCPP_INFO(this->get_logger(), "kp=%.2f", kp);
        RCLCPP_INFO(this->get_logger(), "ki=%.2f", kd);
        RCLCPP_INFO(this->get_logger(), "kd=%.2f", ki);
    }
    void update_param()
    {
        RCLCPP_INFO(this->get_logger(), "----------修改参数----------");
        //param_client_->set_parameters({rclcpp::Parameter("car_name", "奔驰"), rclcpp::Parameter("width", 3.0)});
    }

private:
    rclcpp::SyncParametersClient::SharedPtr param_client_;
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto client = std::make_shared<ParamClient>();
    if (!client->connect_server())
    {
        return 0;
    }
    client->get_param();
    client->update_param();
    client->get_param();
    rclcpp::spin(client);
    rclcpp::shutdown();
    return 0;
}