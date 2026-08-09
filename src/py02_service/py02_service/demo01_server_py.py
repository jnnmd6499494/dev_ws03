import rclpy
from rclpy.node import Node
from base_interfaces_demo.srv import AddInts
class Service(Node):
    def __init__(self):
        super().__init__("python_service_py")
        self.get_logger().info("python写的服务端节点创建！")
        self.service=self.create_service(AddInts,'py_addints_service',self.callback01)
    def callback01(self,req,res):
        res.sum=req.num1+req.num2
        self.get_logger().info(f"收到请求数据：{req.num1}和{req.num2}返回数据{res.sum}")
        return res
def main():
    rclpy.init()
    rclpy.spin(Service())
    rclpy.shutdown()
    return 0
if __name__=='__main__':
    main()