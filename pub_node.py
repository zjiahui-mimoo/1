#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class FaBuNode(Node):
    def __init__(self):
        super().__init__("fa_bu_node")
        self.pub = self.create_publisher(String, "/yyds", 10)
        self.timer = self.create_timer(1.0, self.dingshi_hanshu)
        #创建发布者和定时器

        self.count = 0

    def dingshi_hanshu(self):
        msg = String()
        msg.data = f"发送消息：{self.count}"    #发出去的内容
        self.pub.publish(msg)
        self.get_logger().info(f"已经发出：{msg.data}")
        self.count += 1

def main():
    rclpy.init()
    node = FaBuNode()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == "__main__":
    main()
