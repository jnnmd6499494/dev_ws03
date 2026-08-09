import rclpy
from rclpy.node import Node
from std_msgs.msg import String
class Listener(Node):
    def __init__(self):
        super().__init__("listener_node_py")
        self.get_logger().info(f"python订阅方已创建")
        self.sub_=self.create_subscription(String,"chatter",self.callback01,10)
    def callback01(self,msg):
        self.get_logger().info(f"订阅到的信息为：{msg.data}")
def main():
    rclpy.init()
    rclpy.spin(Listener())
    rclpy.shutdown()

if __name__=="__main__":
    main()