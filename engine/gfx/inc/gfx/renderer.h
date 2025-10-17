#ifndef RENDERER_H
#define RENDERER_H

#include <opencv2/core.hpp>

#include "camera.h"
#include "quad.h"

namespace eng::gfx
{

class renderer
{
    using mat4  = core::math::mat4;
    using vec3  = core::math::vec3;

public:
    explicit renderer (const cv::Size & screen) : screen_ (screen) {}

    const quad * draw_quad (cv::Mat & frame, const camera & cam,
                            const quad & q, cv::Point mouse_pos) const;
    const quad * draw_quads (cv::Mat & frame, const camera & cam,
                             const std::vector<const quad*> & quads,
                             cv::Point mouse_pos) const;
private:
    cv::Size screen_;

    vec3 to_camera (const mat4 & vm, const vec3 & p) const;
    float face_normal_z_cam (const vec3 &p0, const vec3 &p1, const vec3 &p2) const;

    // world coord to screen coord
    bool project_point (const mat4 & vp, const vec3 & p, cv::Point2f & out, float & z_cam) const;

    void prepare_source (const quad & q, cv::Mat & out_bgr, cv::Mat & out_mask) const;
};

}

#endif // RENDERER_H