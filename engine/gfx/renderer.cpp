#include "inc/gfx/renderer.h"

#include <opencv2/imgproc.hpp>

#include "inc/gfx/quad_utils.h"

namespace eng::gfx
{

static cv::Mat make_tiled (const cv::Mat & base, int repsx, int repsy)
{
    int rx = std::max (1, repsx);
    int ry = std::max (1, repsy);
    cv::Mat tiled;
    cv::repeat (base, ry, rx, tiled);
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

/// TODO: tiling is very very slow it is necessary to fix it before any usage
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
        cv::threshold (channel[3], out_mask, 0, 255, cv::THRESH_BINARY);
    }
    else
    {
        out_bgr = src_texture->mat ();
        out_mask = cv::Mat (src_texture->height (), src_texture->width (), CV_8UC1, cv::Scalar (255, 255, 255)).clone ();
    }

    if (q.material_ && q.material_->mode == texture_mode::tiling)
    {
        out_bgr  = make_tiled (out_bgr, q.material_->reps_x, q.material_->reps_y);
        out_mask = make_tiled (out_mask, q.material_->reps_x, q.material_->reps_y);
    }
}

core::math::vec3 renderer::to_camera (const mat4& vm, const vec3& p) const
{
    float w;
    vec3 cam = vm.transform_point (p, w);
    if (std::fabs(w) > min_for_division)
        cam = cam * (1. / w);
    return cam;
}

// (TL,TR,BR,BL)
float renderer::face_normal_z_cam (const vec3& p0, const vec3& p1, const vec3& p2) const
{
    vec3 e1 { p1.x - p0.x, p1.y - p0.y, p1.z - p0.z };
    vec3 e2 { p2.x - p0.x, p2.y - p0.y, p2.z - p0.z };
    vec3 n {
        e1.y * e2.z - e1.z * e2.y,
        e1.z * e2.x - e1.x * e2.z,
        e1.x * e2.y - e1.y * e2.x
    };
    return n.z;
}

const quad * renderer::draw_quads (cv::Mat &frame, const camera &cam, const std::vector<const quad *> &quads,
                                   cv::Point mouse_pos) const
{
    if (quads.empty ()) return nullptr;

    const mat4 view = cam.view ();
    const mat4 proj = cam.projection ();
    const mat4 vp   = mat4::mul (proj, view);

    struct render_item
    {
        std::array <cv::Point2f, 4> dst;
        cv::Mat src_bgr, src_mask;
        float zavg;
        const quad * q;
    };

    std::vector <render_item> items;
    items.reserve (quads.size ());

    auto push_item = [&](const quad* q){
        cv::Mat src_bgr, src_mask;
        prepare_source (*q, src_bgr, src_mask);
        if (src_bgr.empty () || src_mask.empty ()) return;

        mat4 vm = mat4::mul (view, q->model);
        vec3 p0c = to_camera (vm, q->local[0]);
        vec3 p1c = to_camera (vm, q->local[1]);
        vec3 p2c = to_camera (vm, q->local[2]);
        float nz = face_normal_z_cam (p0c, p1c, p2c);
        if (nz >= 1.f) return; /// TODO: this is not correct but works :)

        std::array <cv::Point2f, 4> dst{};
        std::array <float, 4> z{};
        float zsum_cam = 0.f; float t{};
        bool ok = true;

        for (int i = 0; i < 4; i++)
        {
            vec3 pc = to_camera (vm, q->local[i]);
            zsum_cam += pc.z;
            if (!project_point (vp, q->model.transform_point (q->local[i], t), dst[i], z[i]))
            {
                ok = false;
                break;
            }
        }

        if (!ok) return;

        render_item item;
        item.dst = dst;
        item.src_bgr = std::move (src_bgr);
        item.src_mask = std::move (src_mask);
        item.zavg = zsum_cam / 4.f;
        item.q = q;
        items.emplace_back (std::move (item));
    };



    for (const quad *q : quads)
    {
        if (!q) continue;

        const float q_size_x = world_size_x (*q);
        const float q_size_y = world_size_y (*q);
        const float S = q_size_x * q_size_y;
        bool should_tessellate = S >= 2 * 4 * 4;

        if (!should_tessellate) {
            push_item (q);
        } else {
            const int N = 4;

            for (int i = 0; i < N; i++)
            {
                for (int j = 0; j < N; j++)
                {
                    float s0 = i * (1.f / N), s1 = (i + 1) * (1.f / N);
                    float t0 = j * (1.f / N), t1 = (j + 1) * (1.f / N);

                    quad sub = make_subquad (*q, s0,t0, s1,t1);
                    push_item(&sub);
                }
            }
        }
    }

    std::sort (items.begin (), items.end (), [] (const render_item & a, const render_item & b)
    {
        return a.zavg < b.zavg;
    });

    const quad * hit_quad{};
    for (auto &it : items)
    {
        cv::Size texture_size_ {it.src_bgr.cols, it.src_bgr.rows};
        std::vector <cv::Point2f> src =
        {
            {0.f, 0.f},
            {static_cast<float> (texture_size_.width), 0.f},
            {static_cast<float> (texture_size_.width), static_cast<float> (texture_size_.height)},
            {0.f, static_cast<float> (texture_size_.height)}
        };
        cv::Mat ptr = cv::getPerspectiveTransform (src, std::vector<cv::Point2f> (it.dst.begin (), it.dst.end ()));

        /// mouse hit test
        {
            const cv::Point2f p = cv::Point2f (static_cast<float> (mouse_pos.x),
                                               static_cast<float> (mouse_pos.y));

            auto sgn = [] (const cv::Point2f &a, const cv::Point2f &b, cv::Point2f &c)
            {
                return (a.x - c.x) * (b.y - c.y) - (b.x - c.x) * (a.y - c.y);
            };
            bool b1 = sgn (p, it.dst[0], it.dst[1]) < 0.f;
            bool b2 = sgn (p, it.dst[1], it.dst[2]) < 0.f;
            bool b3 = sgn (p, it.dst[2], it.dst[3]) < 0.f;
            bool b4 = sgn (p, it.dst[3], it.dst[0]) < 0.f;

            if ((b1 == b2) && (b2 == b3) && (b3 == b4))
            {
                cv::Mat inv;
                if (cv::invert (ptr, inv))
                {
                    std::vector<cv::Point2f> in{ cv::Point2f(p.x, p.y) };
                    std::vector<cv::Point2f> out;
                    cv::perspectiveTransform(in, out, inv);

                    double u = out[0].x;
                    double v = out[0].y;
                    int ix = static_cast<int> (std::floor (u));
                    int iy = static_cast<int> (std::floor (v));

                    if (ix >= 0 && iy >= 0 && ix < it.src_mask.cols && iy < it.src_mask.rows)
                    {
                        uchar a = it.src_mask.at<uchar> (iy, ix);
                        if (a > 16)
                        {
                            hit_quad = it.q;
                        }
                    }
                }
            }
        }

        cv::Mat warped (it.src_bgr.size (), CV_8UC3, cv::Scalar (0, 0, 0)),
                warped_mask (it.src_mask.size (), CV_8U, cv::Scalar (0, 0, 0));
        cv::warpPerspective (it.src_bgr, warped, ptr, frame.size (), cv::INTER_NEAREST, cv::BORDER_REPLICATE);
        cv::warpPerspective (it.src_mask, warped_mask, ptr, frame.size (), cv::INTER_NEAREST, cv::BORDER_CONSTANT, cv::Scalar (0, 0, 0));

        cv::threshold(warped_mask, warped_mask, 0, 255, cv::THRESH_BINARY);
        warped.copyTo (frame, warped_mask);
    }

    return hit_quad;
}


const quad * renderer::draw_quad (cv::Mat & frame, const camera & cam, const quad & q,
                                  cv::Point mouse_pos) const
{
    std::vector<const quad *> quads {&q};
    return draw_quads (frame, cam, quads, mouse_pos);
}



}
