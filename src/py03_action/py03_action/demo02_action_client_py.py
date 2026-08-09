import rclpy
from rclpy.node import Node 
from base_interfaces_demo.action import Progress
from rclpy.action import ActionClient
import sys
class ProgressActionClient(Node):
    def __init__(self):
        super().__init__('progress_action_client_py')
        self.get_logger().info('动作客户端创建！')
        self.client_=ActionClient(
            self,
            Progress,
            "get_sum_action"
            )
    def send_goal(self,num):
        self.get_logger().info('正在连接动作服务端')
        while not self.client_.wait_for_server(1):
            self.get_logger().info('正在连接动作服务端')
        self.get_logger().info('连接成功')
        goal_msg=Progress.Goal()
        goal_msg.num=num
        self.future=self.client_.send_goal_async(goal_msg,self.feedback_callback)
        self.future.add_done_callback(self.goal_response_callback)
    def goal_response_callback(self,future):
        goal_handle=future.result()
        #判断目标是否被正常接收
        if not goal_handle.accepted:
            self.get_logger().info('目标被拒绝了！')
            return
        self.get_logger().info("目标被接收，正在处理中...")
        #处理最终响应结果
        self.result_future = goal_handle.get_result_async()
        self.result_future.add_done_callback(self.get_result_callback)
    def get_result_callback(self,future):
        result = future.result().result
        self.get_logger().info(f"最终响应结果:{result.sum}")
    def feedback_callback(self,feedback_msg):
        progress=feedback_msg.feedback.progress
        self.get_logger().info(f'连续反馈数据：{progress}')

def main():
    if len(sys.argv) != 2:
        print('请提交一个整形数据')
        return
    rclpy.init()
    client=ProgressActionClient()
    client.send_goal(int(sys.argv[1]))
    rclpy.spin(client)
    rclpy.shutdown()
    return;
if __name__ == '__main__':
    main()