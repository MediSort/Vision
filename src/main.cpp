#include <rclcpp/rclcpp.hpp>
#include "streamer_node.hpp"

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);

    try {
        auto node = std::make_shared<vision::StreamerNode>();
        rclcpp::spin(node);
    } catch (const std::exception& e) {
        rclcpp::shutdown();
        return 1;
    }

    rclcpp::shutdown();
    return 0;
}
