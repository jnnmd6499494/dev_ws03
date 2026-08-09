import rclpy
from rclpy.node import Node
from base_interfaces_demo.srv import AddInts
import sys
class Client(Node):
    def __init__(self):
        super().__init__('py_client_py')
        self.client_=self.create_client(AddInts,'py_addints_service')
        if not self.connect():
            return 0
        else:
            self.send_quest()
            self.receive_response()
    def connect(self):
        while not self.client_.wait_for_service(1):
            if not rclpy.ok():
                self.get_logger().warn("连接失败")
                return False
            self.get_logger().info("正在连接中...")
        self.get_logger().info("连接成功！")
        return True
    def send_quest(self):
        self.req = AddInts.Request()
        self.req.num1=int(sys.argv[1])
        self.req.num2=int(sys.argv[2])
        self.future=self.client_.call_async(self.req)
    def receive_response(self):
        rclpy.spin_until_future_complete(self,self.future)
        if self.future.result() is not None:
            response = self.future.result()
            self.get_logger().info(f"响应结果：{response.sum}")
        else:
            self.get_logger().info("请求异常")
def main():
    rclpy.init()
    client=Client()
    rclpy.shutdown()
    return 0
if __name__=='__main__':
    main()