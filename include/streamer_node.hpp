#ifndef STREAMER_NODE_HPP
#define STREAMER_NODE_HPP

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <std_msgs/msg/header.hpp>
#include <cv_bridge/cv_bridge.h>
#include <image_transport/image_transport.hpp>

#include "camera.hpp"
#include <memory>
#include <string>

namespace vision {

class StreamerNode : public rclcpp::Node {
public:
    StreamerNode();
    ~StreamerNode();

private:
    void timerCallback();
    void initializeParameters();
    void initializePublishers();

    sensor_msgs::msg::Image::SharedPtr cvMatToImageMsg(
        const cv::Mat& image, 
        const std::string& encoding,
        const std_msgs::msg::Header& header);

    std::unique_ptr<Camera> camera_;
    rclcpp::TimerBase::SharedPtr timer_;

    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr colorPub_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr depthPub_;
    rclcpp::Publisher<sensor_msgs::msg::CameraInfo>::SharedPtr cameraInfoPub_;

    int width_;
    int height_;
    int fps_;
    std::string frameId_;
    double publishRate_;

    uint64_t frameCount_;
};

}

#endif
