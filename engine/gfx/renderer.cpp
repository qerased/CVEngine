#include "inc/gfx/renderer.h"

#include <opencv2/imgproc.hpp>

namespace eng::gfx
{

static cv::Mat make_tiled (const cv::Mat & base, int repsx, int repsy)
{
    int rx = std::max (1, repsx);
    int ry = std::max (1, repsy);
    cv::Mat tiled;
    cv::repeat (base, rx, ry, tiled);
    return tiled;
}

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

void renderer::prepare_source(const quad &q, cv::Mat &out_bgr, cv::Mat &out_mask) const
{
    texture * src_texture = nullptr;
    if (q.material_ && q.material_->texture_ && q.material_->texture_->valid ())
        src_texture = q.material_->texture_.get ();
    else if (q.texture_ && q.texture_->valid ())
        src_texture = q.texture_.get ();
    else
    {
        out_bgr.release ();
        out_mask.release ();
        return;
    }

    if (src_texture->has_alpha ())
    {
        std::vector <cv::Mat> channel;
        cv::split (src_texture->mat (), channel);
        cv::merge (std::vector<cv::Mat> {channel[0], channel[1], channel[2]}, out_bgr);
        out_mask = channel[3].clone ();
    }
    else
    {
        out_bgr = q.texture_->mat ();
        out_mask = cv::Mat (src_texture->width (), src_texture->height (), CV_8UC1, cv::Scalar (255, 255, 255)).clone ();
    }

    if (q.material_ && q.material_->mode == texture_mode::tiling)
    {
        out_bgr  = make_tiled (out_bgr, q.material_->reps_x, q.material_->reps_y);
        out_mask = make_tiled (out_mask, q.material_->reps_x, q.material_->reps_y);
    }
}


void renderer::draw_quads(cv::Mat &frame, const camera &cam, const std::vector<const quad *> &quads) const
{
    for (const quad * q : quads)
        draw_quad (frame, cam, *q);
}


/// TODO: tiling is very very slow it is necessary to fix it before any usage
void renderer::draw_quad (cv::Mat &frame, const camera &cam, const quad &q) const
{
    texture * src_texture = nullptr;
    if (q.material_ && q.material_->texture_ && q.material_->texture_->valid ())
        src_texture = q.material_->texture_.get ();
    else if (q.texture_ && q.texture_->valid ())
        src_texture = q.texture_.get ();
    else return;

    cv::Mat src_mask {};
    cv::Mat src_texture_bgr{};

    prepare_source (q, src_texture_bgr, src_mask);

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

    cv::Size texture_size_ {src_texture_bgr.cols, src_texture_bgr.rows};
    std::vector <cv::Point2f> src =
        {
            {0.f, 0.f},
            {static_cast<float> (texture_size_.width), 0.f},
            {static_cast<float> (texture_size_.width), static_cast<float> (texture_size_.height)},
            {0.f, static_cast<float> (texture_size_.height)}
        };
    cv::Mat ptr = cv::getPerspectiveTransform (src, std::vector<cv::Point2f> (dst.begin (), dst.end ()));

    cv::Mat warped, warped_mask;
    cv::warpPerspective ((src_texture_bgr.empty () ? q.texture_->mat () : src_texture_bgr),
                         warped, ptr, frame.size (), cv::INTER_LINEAR,
                         cv::BORDER_CONSTANT);

    cv::warpPerspective (src_mask, warped_mask, ptr, frame.size (), cv::INTER_NEAREST);

    warped.copyTo (frame, warped_mask);
}



}
