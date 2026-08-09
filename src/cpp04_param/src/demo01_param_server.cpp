#include "rclcpp/rclcpp.hpp"
class ParamServer : public rclcpp::Node
{
public:
    ParamServer() : Node("my_param_server_cpp", rclcpp::NodeOptions().allow_undeclared_parameters(true))
    {
        RCLCPP_INFO(this->get_logger(), "参数服务端创建！");
    }
    // 增添参数
    void declare_param()
    {
        RCLCPP_INFO(this->get_logger(), "----------增添参数----------");
        this->declare_parameter("car_name", "tiger");
        this->declare_parameter("width", 1.55);
        this->declare_parameter("wheel_counts", 4);
        // 也可以增添参数，前提：允许删除语句被调用rclcpp::NodeOptions().allow_undeclared_parameters(true)
        this->set_parameter(rclcpp::Parameter("height", 2.00)); // 未声明的方式
    }
    // 删除参数
    void undeclared_param()
    {
        RCLCPP_INFO(this->get_logger(), "----------删除参数----------");
        RCLCPP_INFO(this->get_logger(), "删除前是否含有height?%d", this->has_parameter("height"));
        this->undeclare_parameter("height");
        /*
        this->undeclare_parameter("car_name");
        这句话执行会异常，因为虽然有rclcpp::NodeOptions().allow_undeclared_parameters(true)
        但是只能删除this->set_parameter(rclcpp::Parameter("height",2.00));这种未声明的。
        不能删除this->declare_parameter("wheel_counts",4);这种声明的。
        */
        RCLCPP_INFO(this->get_logger(), "删除后是否含有height?%d", this->has_parameter("height"));
    }
    // 修改参数
    void update_param()
    {
        RCLCPP_INFO(this->get_logger(), "----------修改参数----------");
        this->set_parameter(rclcpp::Parameter("width", 1.65));
        RCLCPP_INFO(this->get_logger(), "width=%.2f", this->get_parameter("width").as_double());
    }
    // 查询参数
    void get_param()
    {
        RCLCPP_INFO(this->get_logger(), "----------查询参数----------");
        // 获取指定参数
        RCLCPP_INFO(this->get_logger(), "car_name=%s", this->get_parameter("car_name").as_string().c_str());
        RCLCPP_INFO(this->get_logger(), "width=%.2f", this->get_parameter("width").as_double());
        RCLCPP_INFO(this->get_logger(), "wheel_counts=%ld", this->get_parameter("wheel_counts").as_int());
        RCLCPP_INFO(this->get_logger(), "height=%.2f", this->get_parameter("height").as_double());
        // 获取一些参数
        auto params = this->get_parameters({"car_name", "width", "wheel_counts"});
        for (int i = 0; i < 3; i++)
        {
            RCLCPP_INFO(this->get_logger(), "%s=%s", params[i].get_name().c_str(), params[i].value_to_string().c_str());
        }
        // 判断是否包含
        RCLCPP_INFO(this->get_logger(), "首否包含car_name?%d", this->has_parameter("car_name"));
    }
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ParamServer>();
    node->declare_param();
    node->get_param();
    node->update_param();
    node->undeclared_param();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}