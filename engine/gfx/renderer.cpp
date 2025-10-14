#include "inc/gfx/renderer.h"

#include <opencv2/imgproc.hpp>

namespace eng::gfx
{

bool renderer::project_point (const mat4 &vp, const vec3 &p, cv::Point2f &out, float &z_cam) const
{
    float w;
    vec3 clip = vp.transform_point (p, w);

    if (w <= min_for_division)
        return false;

    float x = clip.x / w;
    float y = clip.y / w;
    float z = clip.z / w;

    out.x = ( x * 0.5f + 0.5f) * screen_.width;
    out.y = (-y * 0.5f + 0.5f) * screen_.height;
    z_cam = z;

    return true;
}

void renderer::draw_quad (cv::Mat &frame, const camera &cam, const quad &q) const
{
    if (!q.texture_ || !q.texture_->valid ())
        return;

    mat4 vp = mat4::mul (cam.projection (), cam.view ());
    std::array<cv::Point2f, 4> dst{};
    float z[4]{};

    for (int i = 0; i < 4; i++)
    {
        float w;
        vec3 world = q.model.transform_point (q.local[i], w);
        if (!project_point (vp, world, dst[i], z[i]))
            return;
    }

    cv::Size texture_size_ {q.texture_->width (), q.texture_->height ()};
    std::vector <cv::Point2f> src =
        {
            {0.f, 0.f},
            {static_cast<float> (texture_size_.width), 0.f},
            {static_cast<float> (texture_size_.width), static_cast<float> (texture_size_.height)},
            {0.f, static_cast<float> (texture_size_.height)}
        };
    cv::Mat ptr = cv::getPerspectiveTransform (src, std::vector<cv::Point2f> (dst.begin (), dst.end ()));

    cv::Mat layer (frame.size (), frame.type (), cv::Scalar (0, 0, 0));
    cv::Mat mask (texture_size_, CV_8UC1, cv::Scalar (255, 255, 255));
    cv::Mat texture_bgr{};

    if (q.texture_->has_alpha ())
    {
        std::vector <cv::Mat> channel;
        cv::split (q.texture_->mat (), channel);
        cv::merge (std::vector<cv::Mat> {channel[0], channel[1], channel[2]}, texture_bgr);
        mask = channel[3].clone ();
    }
    else
        texture_bgr = q.texture_->mat ();


    cv::Mat warped, warped_mask;
    cv::warpPerspective ((texture_bgr.empty () ? q.texture_->mat () : texture_bgr),
                         warped, ptr, frame.size (), cv::INTER_LINEAR,
                         cv::BORDER_CONSTANT);

    cv::warpPerspective (mask, warped_mask, ptr, frame.size (), cv::INTER_NEAREST);

    warped.copyTo (frame, warped_mask);
}



}
