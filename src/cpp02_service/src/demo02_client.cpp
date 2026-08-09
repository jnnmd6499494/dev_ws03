#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/srv/add_ints.hpp"
using base_interfaces_demo::srv::AddInts;
using namespace std::chrono_literals;
class Client : public rclcpp::Node
{
public:
    Client() : Node("cpp_addints_client")
    {
        RCLCPP_INFO(this->get_logger(), "cpp两个整数相加的客户端创建");
        client_ = this->create_client<AddInts>("add_ints");
    }
    bool connect_server()
    {
        while (!client_->wait_for_service(1s))
        {
            if (!rclcpp::ok())
            {
                RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "连接失败！");
                return false;
            }
            RCLCPP_INFO(this->get_logger(), "正在连接服务端...");
        }
        RCLCPP_INFO(this->get_logger(), "已经连接上服务端，可以发送请求");
        return true;
    }
    auto send_request(int32_t num1, int32_t num2)
    {
        auto req = std::make_shared<AddInts::Request>();
        req->num1 = num1;
        req->num2 = num2;
        return client_->async_send_request(req);
    }

private:
    rclcpp::Client<AddInts>::SharedPtr client_;
};
int main(int argc, char **argv)
{
    if (argc != 3)
    {
        RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "请提交两个整形数据！");
        return 0;
    }
    rclcpp::init(argc, argv);
    auto client = std::make_shared<Client>();
    if (client->connect_server())
    {
        auto future = client->send_request(atoi(argv[1]), atoi(argv[2]));
        RCLCPP_INFO(client->get_logger(), "已经发送请求%d，%d", atoi(argv[1]), atoi(argv[2]));
        if (rclcpp::spin_until_future_complete(client, future) == rclcpp::FutureReturnCode::SUCCESS)
        {
            RCLCPP_INFO(client->get_logger(), "响应结果：%d", future.get()->sum);
        }
        else
        {
            RCLCPP_INFO(client->get_logger(), "请求异常");
        }
    }
    rclcpp::shutdown();
    return 0;
}