#ifndef DEBUG_DRAW_H
#define DEBUG_DRAW_H
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

#include "gfx/inc/gfx/camera.h"

namespace eng::debug
{

struct debug_draw
{
private:
    static bool project_point (const core::math::mat4 & view,
                               const core::math::mat4 & projection,
                               const cv::Size & screen,
                               const core::math::vec3 & p,
                               cv::Point2f & out)
    {
        const core::math::mat4 vp = core::math::mat4::mul(projection, view);
        float w;
        core::math::vec3 clip = vp.transform_point(p, w);

        if (w <= 0.0f) return false;

        const float inv_w = 1.0f / w;
        const float ndc_x = clip.x * inv_w;
        const float ndc_y = clip.y * inv_w;
        const float ndc_z = clip.z * inv_w;

        if (ndc_z < -1.0f || ndc_z > 1.0f) return false;

        const float x = ( ndc_x * 0.5f + 0.5f) * screen.width;
        const float y = (-ndc_y * 0.5f + 0.5f) * screen.height;
        out = { x, y };
        return true;
    }

    static void draw_world_line (cv::Mat & frame, const gfx::camera & cam, const cv::Size & screen,
                                 const core::math::vec3 a, const core::math::vec3 b,
                                 const cv::Scalar & color, int thickness = 1)
    {
        core::math::vec3 clipped_a, clipped_b;
        if (!clip_to_near (cam.view (), cam.z_near (), a, b, clipped_a, clipped_b))
            return;

        cv::Point2f pa, pb;
        bool okA = project_point (cam.view (), cam.projection (), screen, clipped_a, pa);
        bool okB = project_point (cam.view (), cam.projection (), screen, clipped_b, pb);
        if (!okA || !okB) return;

        cv::Point A = {static_cast<int> (pa.x), static_cast<int> (pa.y)};
        cv::Point B = {static_cast<int> (pb.x), static_cast<int> (pb.y)};
        cv::line (frame, A, B, color, thickness, cv::LINE_AA);
    }

    static bool clip_to_near(const core::math::mat4 & view,
                             float z_near,
                             const core::math::vec3 & A_world,
                             const core::math::vec3 & B_world,
                             core::math::vec3 & A_world_clipped,
                             core::math::vec3 & B_world_clipped)
    {
        float wA, wB;
        core::math::vec3 Ac = view.transform_point(A_world, wA);
        core::math::vec3 Bc = view.transform_point(B_world, wB);

        const float zNearCam = -z_near;
        const bool A_behind = (Ac.z > zNearCam);
        const bool B_behind = (Bc.z > zNearCam);

        if (A_behind && B_behind)
        {
            return false;
        }

        A_world_clipped = A_world;
        B_world_clipped = B_world;

        if (A_behind != B_behind) {
            const float t = (zNearCam - Ac.z) / (Bc.z - Ac.z);
            core::math::vec3 P
            {
                A_world.x + t * (B_world.x - A_world.x),
                A_world.y + t * (B_world.y - A_world.y),
                A_world.z + t * (B_world.z - A_world.z)
            };

            if (A_behind) A_world_clipped = P;
            else B_world_clipped = P;
        }

        return true;
    }


public:

static void draw_axes_gizmo (cv::Mat &frame, const cv::Size &screen,
                           const gfx::camera &cam,
                           int size_px = 90, int margin = 12)
{
    const float anchor_dist = 1.0f;
    const float axis_len_w  = 0.5f;
    const float max_pix_len = static_cast<int> (std::round (size_px * 0.45f));

    const cv::Point gizmo_center (screen.width - margin - size_px / 2,
                                  screen.height - margin - size_px / 2);

    const core::math::vec3 eye = cam.pos ();
    const core::math::vec3 fwd = cam.forward ();
    const core::math::vec3 anchor_w = eye + fwd * anchor_dist;

    const core::math::vec3 xw {axis_len_w, 0, 0};
    const core::math::vec3 yw {0, axis_len_w, 0};
    const core::math::vec3 zw {0, 0, -axis_len_w};

    cv::Point2f o2d, x2d, y2d, z2d;
    if (!project_point (cam.view (), cam.projection (), screen, anchor_w, o2d)) return;

    bool okx = project_point (cam.view (), cam.projection (), screen, anchor_w + xw, x2d);
    bool oky = project_point (cam.view (), cam.projection (), screen, anchor_w + yw, y2d);
    bool okz = project_point (cam.view (), cam.projection (), screen, anchor_w + zw, z2d);

    cv::Point2f dx = okx ? (x2d - o2d) : cv::Point2f{0,0};
    cv::Point2f dy = oky ? (y2d - o2d) : cv::Point2f{0,0};
    cv::Point2f dz = okz ? (z2d - o2d) : cv::Point2f{0,0};

    auto len2sq = [] (const cv::Point2f & v){ return std::sqrt(v.x * v.x + v.y * v.y); };
    float lx = len2sq (dx); float ly = len2sq (dy); float lz = len2sq (dz);
    float max_len = std::max ({ lx, ly, lz, 1e-6f });
    float s = std::min (1.f, static_cast<float> (max_pix_len) / max_len);

    cv::Rect box (gizmo_center.x - size_px / 2, gizmo_center.y - size_px / 2, size_px, size_px);
    cv::rectangle (frame, box, {90, 90, 90}, 1, cv::LINE_AA);

    const cv::Scalar x_col (0, 0, 255), y_col (0, 255, 0), z_col (255, 0, 0);


    auto draw_axis = [&] (const cv::Point2f & d, const cv::Scalar & col, const char * label)
    {
        if (d.x == 0 && d.y == 0) return;

        cv::Point end = gizmo_center + cv::Point (static_cast<int> (std::round (d.x * s)),
                                                  static_cast<int> (std::round (d.y * s)));
        cv::line (frame, gizmo_center, end, col, 2, cv::LINE_AA);

        cv::Point2f dn = d;
        float L = std::sqrt (dn.x * dn.x + dn.y * dn.y);
        if (L > 1e-6f) { dn.x /= L; dn.y /= L; }
        cv::Point labelPos = end + cv::Point(static_cast<int> (std::round (dn.x * 6.f)),
                                             static_cast<int> (std::round (dn.y * 6.f)));
        cv::putText (frame, label, labelPos,
            cv::FONT_HERSHEY_SIMPLEX, 0.45, col,
            1, cv::LINE_AA);
    };

    if (okx) draw_axis (dx, x_col, "X");
    if (oky) draw_axis (dy, y_col, "Y");
    if (okz) draw_axis (dz, z_col, "Z");
}

static void show_grid_y (cv::Mat & frame, const cv::Size & screen, const gfx::camera & cam,
                         float y_level = 0.f, float half_size = 10.f, float step = 1.f)
{
    cv::Scalar color {90, 90, 90};
    for (float z = -half_size; z < half_size; z += step)
        draw_world_line (frame, cam, screen,
            core::math::vec3{-half_size, y_level, z},
            core::math::vec3{+half_size, y_level, z},
            color);

    for (float x = -half_size; x < half_size; x += step)
        draw_world_line (frame, cam, screen,
            core::math::vec3{x, y_level, -half_size},
            core::math::vec3{x, y_level, +half_size},
            color);

    draw_world_line (frame, cam, screen,
        core::math::vec3{-half_size, y_level, 0},
        core::math::vec3{+half_size, y_level, 0},
        cv::Scalar (120, 120, 120), 2);

    draw_world_line (frame, cam, screen,
        core::math::vec3{0, y_level, -half_size},
        core::math::vec3{0, y_level, +half_size},
        cv::Scalar (120, 120, 120), 2);
}

};

}

#endif // DEBUG_DRAW_H