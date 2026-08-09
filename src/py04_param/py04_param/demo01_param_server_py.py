import rclpy
from rclpy.node import Node
from rclpy.parameter import Parameter
class ParamServer(Node):
    def __init__(self):
        super().__init__("my_param_server_cpp")
        self.get_logger().info("参数服务端创建！")
    def declare_param(self):
        self.get_logger().info("----------增添参数----------")
        self.declare_parameter("kp",-2.5)
        self.declare_parameter('ki',-0.004)
        self.declare_parameter('kd',0.2)        
    def get_param(self):
        self.get_logger().info("----------查询参数----------")
        kp=self.get_parameter('kp')
        ki=self.get_parameter('ki')
        kd=self.get_parameter('kd')
        self.get_logger().info(f"{kp.name}={kp.value}|{ki.name}={ki.value}|{kd.name}={kd.value}")
    def update_param(self):
        self.get_logger().info("----------设置参数----------")
        self.set_parameters([Parameter('kp', value=-3.0), Parameter('kd', value=0.3)])

def main():
    rclpy.init()
    server=ParamServer()
    server.declare_param()
    server.get_param()
    server.update_param()
    server.get_param()
    rclpy.spin(server)
    rclpy.shutdown()
    return