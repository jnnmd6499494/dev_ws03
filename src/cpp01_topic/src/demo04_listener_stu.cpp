#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/msg/student.hpp"
using base_interfaces_demo::msg::Student;
using std::placeholders::_1;
class Listener : public rclcpp::Node
{
public:
    Listener() : Node("student_subscriber")
    {
        RCLCPP_INFO(this->get_logger(), "cpp自定义接口的订阅节点创建");
        sub_ = this->create_subscription<Student>("topic_stu", 10,
                                                  std::bind(&Listener::callback01, this, _1));
    }

private:
    rclcpp::Subscription<Student>::SharedPtr sub_;
    void callback01(const Student &msg)
    {
        RCLCPP_INFO(this->get_logger(), "学生姓名：%s，年龄：%d，身高：%.2fm",
                    msg.name.c_str(), msg.age, msg.height);
    }
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Listener>());
    rclcpp::shutdown();
    return 0;
}