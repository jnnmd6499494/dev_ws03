#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/srv/add_ints.hpp"
using std::placeholders::_1;
using std::placeholders::_2;
class Servie : public rclcpp::Node
{
public:
    Servie() : Node("cpp_addints_service")
    {
        RCLCPP_INFO(this->get_logger(), "cpp两个整数相加服务端创建");
        service_ = this->create_service<base_interfaces_demo::srv::AddInts>
        ("add_ints", std::bind(&Servie::callback01, this, _1, _2));
    }

private:
    rclcpp::Service<base_interfaces_demo::srv::AddInts>::SharedPtr service_;
    void callback01(const base_interfaces_demo::srv::AddInts::Request::SharedPtr req,
                    const base_interfaces_demo::srv::AddInts::Response::SharedPtr res)
    {
        res->sum = req->num1 + req->num2;
        RCLCPP_INFO(this->get_logger(), "服务端收到的请求数据：num1=%d，num2=%d，响应数据sum=%d",
                    req->num1, req->num2, res->sum);
    }
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Servie>());
    rclcpp::shutdown();
    return 0;
}