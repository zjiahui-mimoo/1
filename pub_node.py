#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from my_interfaces.srv import SetFreq
from my_interfaces.action import WaitCount


class FaBuNode(Node):
    def __init__(self):
        super().__init__("fa_bu_node")
        self.pub = self.create_publisher(String, "/yyds", 10)

        # 记录频率
        self.freq = 1.0
        #周期
        self.period = 1.0 / self.freq
        self.timer = self.create_timer(self.period, self.dingshi_hanshu)

        # 新增：创建服务
        self.srv_server = self.create_service(
                SetFreq,
                "/set_freq",
                self.service_callback
        )

        self.count = 0


    def dingshi_hanshu(self):
        msg = String()
        msg.data = "helloworld"   # 固定发送 helloworld
        self.pub.publish(msg)   #发
        self.get_logger().info(f"已经发出：{msg.data}") #py自己看的
        self.count += 1



    def service_callback(self, request, response):
        if request.freq > 0:
            self.freq = request.freq
            self.period = 1.0 / self.freq
            self.destroy_timer(self.timer)
            self.timer = self.create_timer(self.period, self.dingshi_hanshu)
            response.success = True
            response.message = f"频率改成 {request.freq}"
        else:
            response.success = False
            response.message = "频率必须大于 0"
        return response


def main():
    rclpy.init()
    node = FaBuNode()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == "__main__":
    main()
