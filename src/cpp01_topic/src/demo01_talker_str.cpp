#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
using namespace std::chrono_literals;
class Talker : public rclcpp::Node
{
public:
  Talker() : Node("talker_node_cpp"), count(1)
  {
    RCLCPP_INFO(this->get_logger(), "cpp发布节点创建！");
    publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
    timer_ = this->create_wall_timer(1s, std::bind(&Talker::on_timer, this));
  }

private:
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  size_t count = 1;
  void on_timer()
  {
    auto message = std_msgs::msg::String();
    message.data = "hello world!" + std::to_string(count++);
    RCLCPP_INFO(this->get_logger(), "发布方发布的消息:%s", message.data.c_str());
    publisher_->publish(message);
  }
};
int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Talker>());
  rclcpp::shutdown();
  return 0;
}
/*
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
using namespace std::chrono_literals;
class MyNode : public rclcpp::Node
{
public:
  MyNode() : Node("MyNodeName") //, count(1)变量初始化列表
  {
    RCLCPP_INFO(this->get_logger(), "cpp节点创建！");
    // 创建定时器，发布者，订阅者，服务端等
  }

private:
  // 变量声明
  // 回调函数
};
int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MyNode>());
  rclcpp::shutdown();
  return 0;
}
*/

