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
    static bool project_point (const core::math::mat4 & view, const core::math::mat4 & projection,
                               const cv::Size & screen, const core::math::vec3 & p,
                               cv::Point2f & out)
    {
        core::math::mat4 vp = core::math::mat4::mul (projection, view);
        float w;
        core::math::vec3 clip = vp.transform_point (p, w);
        if (std::fabs (w) < min_for_division) return false;

        float inv_w = 1.f / w;
        float ndc_x = clip.x * inv_w;
        float ndc_y = clip.y * inv_w;

        float x = ( ndc_x * 0.5f + 0.5f) * screen.width;
        float y = (-ndc_y * 0.5f + 0.5f) * screen.height;
        out = {x, y};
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


};

}

#endif // DEBUG_DRAW_H