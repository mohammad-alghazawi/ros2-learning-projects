#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from example_interfaces.msg import Int64
from example_interfaces.srv import SetBool

class NumberCounterNode(Node):
    def __init__(self):
        super().__init__("number_counter")
        self.counter_ = 0
        self.subscriper_ = self.create_subscription(
            Int64, "number", self.callback_number_counter, 10)
        self.publisher_ = self.create_publisher(Int64, "number_count", 10)
        self.server_ = self.create_service(SetBool, "/reset_counter", self.callback_setbool )
        self.get_logger().info("Number Counter has been started.")
        
    def callback_number_counter(self, msg:Int64):
        self.get_logger().info(str(msg.data + self.counter_))
        self.counter_ += msg.data 
        new_msg = Int64()
        new_msg.data = self.counter_
        self.publisher_.publish(new_msg)
            
    def callback_setbool(self, request: SetBool.Request, response: SetBool.Response):
        if request.data:
            self.counter_ = 0
            response.success = True
            response.message = "Counter has been reset"
        else:
            response.success = False
            response.message = 'Counter has not been reset'
        
        return response

def main(args=None):
    rclpy.init(args=args)
    node = NumberCounterNode()
    rclpy.spin(node)
    rclpy.shutdown()
    
if __name__ == "__main__":
    main()