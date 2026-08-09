import rclpy
from rclpy.node import Node
from base_interfaces_demo.msg import Student
class Talker(Node):
    def __init__(self):
        super().__init__("stu_publisher_py")
        self.get_logger().info("python自定义接口的发布端创建")
        self.pub_=self.create_publisher(Student,"topic_stu",10)
        self.create_timer(1.5,self.callback01)
    def callback01(self):
        msg=Student()
        msg.name="python"
        msg.age=8
        msg.height=1.40
        self.get_logger().info(f"发布的信息为：学生姓名：{msg.name}年龄：{msg.age}身高：{msg.height}")
        self.pub_.publish(msg)

def main():
    rclpy.init()
    rclpy.spin(Talker())
    rclpy.shutdown()