#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/msg/student.hpp"
using namespace std::chrono_literals;

class Talker : public rclcpp::Node
{
public:
    Talker() : Node("student_publisher")
    {
        RCLCPP_INFO(this->get_logger(), "cpp自定义接口的发布节点创建！");
        pub_ = this->create_publisher<base_interfaces_demo::msg::Student>(
            "topic_stu",
            10);
        timer_ = this->create_wall_timer(
            2500ms, std::bind(&Talker::callback01, this));
    }

private:
    rclcpp::Publisher<base_interfaces_demo::msg::Student>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    size_t count = 1;
    void callback01()
    {
        auto msg = base_interfaces_demo::msg::Student();
        msg.age = 10;
        msg.height = 1.45;
        msg.name = "cpp";
        RCLCPP_INFO(
            this->get_logger(),
             "学生姓名：%s，年龄：%d，身高：%.2fm %zu",
              msg.name.c_str(),msg.age, msg.height,count++);
        pub_->publish(msg);
    }
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Talker>());
    rclcpp::shutdown();
    return 0;
}