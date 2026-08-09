#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
using std_msgs::msg::String;
class MyNode : public rclcpp::Node
{
public:
  MyNode() : Node("mynode_cpp","ns")
  {
    pub_ = this->create_publisher<String>("~/peng", 10);
  }

private:
  rclcpp::Publisher<String>::SharedPtr pub_;
};
int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MyNode>());
  rclcpp::shutdown();
  return 0;
}
