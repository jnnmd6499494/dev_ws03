import rclpy
from rclpy.node import Node
from base_interfaces_demo.msg import Student
class Listener(Node):
    def __init__(self):
        super().__init__("stu_subscriber_py")
        self.sub_=self.create_subscription(Student,"topic_stu",self.callback01,10)
    def callback01(self,msg):
        self.get_logger().info(f"订阅到的信息为：学生姓名：{msg.name}年龄：{msg.age}身高：{msg.height}")
        
def main():
    rclpy.init()
    rclpy.spin(Listener())
    rclpy.shutdown()