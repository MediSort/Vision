#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <librealsense2/rs.hpp>
#include <opencv2/opencv.hpp>
#include <memory>
#include <string>

namespace vision {

class Camera {
public:
    Camera();
    ~Camera();

    bool initialize(int width = 640, int height = 480, int fps = 30);
    bool start();
    void stop();
    bool getFrames(cv::Mat& colorImage, cv::Mat& depthImage);

    bool isConnected() const { return isConnected_; }
    std::string getSerialNumber() const { return serialNumber_; }
    float getDepthScale() const { return depthScale_; }

private:
    rs2::pipeline pipeline_;
    rs2::config config_;
    rs2::pipeline_profile profile_;
    
    bool isConnected_;
    bool isStreaming_;
    std::string serialNumber_;
    float depthScale_;

    int width_;
    int height_;
    int fps_;

    bool detectCamera();
};

}

#endif
