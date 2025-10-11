#include "streamer_node.hpp"
#include <chrono>

using namespace std::chrono_literals;

namespace vision {

StreamerNode::StreamerNode()
    : Node("streamer_node"),
      frameCount_(0) {
    
    initializeParameters();

    camera_ = std::make_unique<Camera>();
    
    if (!camera_->initialize(width_, height_, fps_)) {
        throw std::runtime_error("Camera initialization failed");
    }

    if (!camera_->start()) {
        throw std::runtime_error("Camera start failed");
    }

    initializePublishers();

    auto timerPeriod = std::chrono::milliseconds(static_cast<int>(1000.0 / publishRate_));
    timer_ = this->create_wall_timer(
        timerPeriod,
        std::bind(&StreamerNode::timerCallback, this));
}

StreamerNode::~StreamerNode() {
    if (camera_) {
        camera_->stop();
    }
}

void StreamerNode::initializeParameters() {
    this->declare_parameter<int>("width", 640);
    this->declare_parameter<int>("height", 480);
    this->declare_parameter<int>("fps", 30);
    this->declare_parameter<std::string>("frame_id", "camera_link");
    this->declare_parameter<double>("publish_rate", 30.0);

    this->get_parameter("width", width_);
    this->get_parameter("height", height_);
    this->get_parameter("fps", fps_);
    this->get_parameter("frame_id", frameId_);
    this->get_parameter("publish_rate", publishRate_);
}

void StreamerNode::initializePublishers() {
    colorPub_ = this->create_publisher<sensor_msgs::msg::Image>(
        "camera/color/image_raw", 10);
    
    depthPub_ = this->create_publisher<sensor_msgs::msg::Image>(
        "camera/depth/image_raw", 10);
    
    cameraInfoPub_ = this->create_publisher<sensor_msgs::msg::CameraInfo>(
        "camera/camera_info", 10);
}

void StreamerNode::timerCallback() {
    cv::Mat colorImage, depthImage;

    if (!camera_->getFrames(colorImage, depthImage)) {
        return;
    }

    std_msgs::msg::Header header;
    header.stamp = this->now();
    header.frame_id = frameId_;

    auto colorMsg = cvMatToImageMsg(colorImage, "bgr8", header);
    if (colorMsg) {
        colorPub_->publish(*colorMsg);
    }

    auto depthMsg = cvMatToImageMsg(depthImage, "16UC1", header);
    if (depthMsg) {
        depthPub_->publish(*depthMsg);
    }

    auto cameraInfoMsg = std::make_shared<sensor_msgs::msg::CameraInfo>();
    cameraInfoMsg->header = header;
    cameraInfoMsg->width = width_;
    cameraInfoMsg->height = height_;
    cameraInfoPub_->publish(*cameraInfoMsg);

    frameCount_++;
}

sensor_msgs::msg::Image::SharedPtr StreamerNode::cvMatToImageMsg(
    const cv::Mat& image, 
    const std::string& encoding,
    const std_msgs::msg::Header& header) {
    
    if (image.empty()) {
        return nullptr;
    }

    auto msg = std::make_shared<sensor_msgs::msg::Image>();
    msg->header = header;
    msg->height = image.rows;
    msg->width = image.cols;
    msg->encoding = encoding;
    msg->is_bigendian = false;
    msg->step = static_cast<sensor_msgs::msg::Image::_step_type>(image.step);
    
    size_t size = image.step * image.rows;
    msg->data.resize(size);
    memcpy(&msg->data[0], image.data, size);

    return msg;
}

}
