import rclpy
from rclpy.node import Node
from std_msgs.msg import String
class Talker(Node):
    def __init__(self):
        super().__init__("talker_node_py")
        self.get_logger().info("python发布方已创建！") 
        self.publisher_=self.create_publisher(String,"chatter",10)
        self.timer_=self.create_timer(2.0,self.on_timer)
        self.count=1
    def on_timer(self):
        msg=String()
        msg.data="hellow_world(python)!"+str(self.count)
        self.count+=1
        self.publisher_.publish(msg)
        self.get_logger().info(f"发布的数据:{msg.data}")
def main():
    rclpy.init()
    rclpy.spin(Talker())
    rclpy.shutdown()


if __name__ == '__main__':
    main()
'''
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
class MyNode(Node):
    def __init__(self):
        super().__init__("MyNodeName")
        self.get_logger().info("python节点创建") 
        #创建定时器，发布者，订阅者，服务端等
    #回调函数
def main():
    rclpy.init()
    rclpy.spin(MyNode())
    rclpy.shutdown()


if __name__ == '__main__':
    main()
'''