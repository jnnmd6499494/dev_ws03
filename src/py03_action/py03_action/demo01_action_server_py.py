import time
import rclpy
from rclpy.action import ActionServer
from rclpy.node import Node
from base_interfaces_demo.action import Progress
class ProgressActionServer(Node):
    def __init__(self):
        super().__init__("progress_action_server_py")
        self.get_logger().info('动作服务已启动！')   
        self.action_server_=ActionServer(
            self,
            Progress,
            'get_sum_action',
            self.execute_callback)
    def execute_callback(self,goal_handle):
        #1.生成连续反馈
        num=goal_handle.request.num
        sum=0
        for i in range(1,num+1):
            sum += i
            feedback=Progress.Feedback()
            feedback.progress=i/num
            goal_handle.publish_feedback(feedback)
            self.get_logger().info(f"连续反馈{feedback.progress}")
            time.sleep(1.0)
        #2.响应最终结果
        goal_handle.succeed()
        result=Progress.Result()
        result.sum=sum
        self.get_logger().info(f"计算结果{sum}")
        return result

def main():
    rclpy.init()
    server=ProgressActionServer()
    rclpy.spin(server)
    rclpy.shutdown()
        