#include "camera.hpp"
#include <stdexcept>

namespace vision {

Camera::Camera()
    : isConnected_(false),
      isStreaming_(false),
      serialNumber_(""),
      depthScale_(0.0f),
      width_(640),
      height_(480),
      fps_(30) {
}

Camera::~Camera() {
    stop();
}

bool Camera::detectCamera() {
    try {
        rs2::context ctx;
        auto deviceList = ctx.query_devices();
        
        if (deviceList.size() == 0) {
            return false;
        }

        rs2::device device = deviceList[0];
        serialNumber_ = std::string(device.get_info(RS2_CAMERA_INFO_SERIAL_NUMBER));

        isConnected_ = true;
        return true;
    } catch (const rs2::error& e) {
        return false;
    }
}

bool Camera::initialize(int width, int height, int fps) {
    width_ = width;
    height_ = height;
    fps_ = fps;

    if (!detectCamera()) {
        return false;
    }

    try {
        config_.enable_stream(RS2_STREAM_COLOR, width_, height_, RS2_FORMAT_BGR8, fps_);
        config_.enable_stream(RS2_STREAM_DEPTH, width_, height_, RS2_FORMAT_Z16, fps_);
        return true;
    } catch (const rs2::error& e) {
        return false;
    }
}

bool Camera::start() {
    if (!isConnected_) {
        return false;
    }

    if (isStreaming_) {
        return true;
    }

    try {
        profile_ = pipeline_.start(config_);
        auto depthSensor = profile_.get_device().first<rs2::depth_sensor>();
        depthScale_ = depthSensor.get_depth_scale();
        isStreaming_ = true;
        return true;
    } catch (const rs2::error& e) {
        return false;
    }
}

void Camera::stop() {
    if (isStreaming_) {
        try {
            pipeline_.stop();
            isStreaming_ = false;
        } catch (const rs2::error& e) {
        }
    }
}

bool Camera::getFrames(cv::Mat& colorImage, cv::Mat& depthImage) {
    if (!isStreaming_) {
        return false;
    }

    try {
        rs2::frameset frames = pipeline_.wait_for_frames(5000);

        rs2::frame colorFrame = frames.get_color_frame();
        if (colorFrame) {
            const int colorWidth = colorFrame.as<rs2::video_frame>().get_width();
            const int colorHeight = colorFrame.as<rs2::video_frame>().get_height();
            
            colorImage = cv::Mat(cv::Size(colorWidth, colorHeight), CV_8UC3, 
                                 (void*)colorFrame.get_data(), cv::Mat::AUTO_STEP);
            colorImage = colorImage.clone();
        }

        rs2::depth_frame depthFrame = frames.get_depth_frame();
        if (depthFrame) {
            const int depthWidth = depthFrame.get_width();
            const int depthHeight = depthFrame.get_height();
            
            depthImage = cv::Mat(cv::Size(depthWidth, depthHeight), CV_16UC1, 
                                 (void*)depthFrame.get_data(), cv::Mat::AUTO_STEP);
            depthImage = depthImage.clone();
        }

        return !colorImage.empty() && !depthImage.empty();
    } catch (const rs2::error& e) {
        return false;
    }
}

}
