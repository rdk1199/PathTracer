#pragma once

#include <cmath>
#include <iostream>

#include <constants.h>
#include <ray.h>
#include <vector3.h>

class Camera
{
public:
    Camera(Vector3 position, Vector3 forward, Vector3 up, int res_x, int res_y, float focal_length, float x_fov):
        position_(position),
        forward_(forward.normalized()),
        up_(up.normalized()),
        focal_length_(focal_length),
        x_fov_(x_fov),
        res_x_(res_x),
        res_y_(res_y)
    {
        right_ = Vector3::cross(forward_, up_);

        float aspect_ratio = static_cast<float>(res_x)/static_cast<float>(res_y);
        screen_width_ = (2.0 * focal_length_)/(std::tan(kDeg2Rad * x_fov_ / 2.0f));
        screen_height_ = screen_width_/aspect_ratio;

        px_width_ = screen_width_/res_x_;
        px_height_ = screen_height_/res_y_; 

        screen_center_ = position_ + focal_length_ * forward_;

        to_left_edge_ = (-screen_width_ /2.0f) * right_;
        to_top_edge_ = (screen_height_/2.0f) * up_;
    }

    // Get ray from focal point to pixel i,j on screen
    Ray get_camera_ray(int i, int j) const
    {
        Vector3 direction = get_screen_point(i,j) - position_;

        // Assume we start in open air
        return Ray(position_, direction, 1.0, false);
    }

private:

    // Get world position of center of pixel i, j on the screen
    Vector3 get_screen_point(int i, int j) const
    {
        Vector3 x_shift_from_left = (i + 0.5f) * px_width_ * right_;
        Vector3 x_shift = to_left_edge_ + x_shift_from_left;
        Vector3 y_shift_from_top = (-(j + 0.5) * px_height_ * up_);
        Vector3 y_shift = to_top_edge_ + y_shift_from_top;
        return screen_center_ + x_shift + y_shift;
    }

    Vector3 position_;
    Vector3 forward_;
    Vector3 up_;
    Vector3 right_;

    float focal_length_;
    float x_fov_;

    // Image resolution in pixels
    int res_x_;
    int res_y_;

    // Physical width and height of the screen plane
    float screen_width_;
    float screen_height_;

    // Physical width/height of a pixel on the screen plane
    float px_width_;
    float px_height_;

    // World position of center of screen
    Vector3 screen_center_;

    // Vector from screen center to center of left edge
    Vector3 to_left_edge_;

    // Vector from screen center to center of top edge
    Vector3 to_top_edge_;
};

