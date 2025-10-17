#include "game/HUD.h"

#include <opencv2/imgproc.hpp>
#include "core/math/vec3.h"
#include "gfx/gfx_helper.h"

void HUD::init_hud (const std::shared_ptr<eng::gfx::texture_manager> & texture_manager)
{
    texture_manager_ = texture_manager;

    /// load necessary textures here
    crosshair_ = texture_manager_->load (std::string (RES_DIR) + "crosshair.png");
    muzzle_flash_ = texture_manager_->load (std::string (RES_DIR) + "MuzzleFlash.png");
}

void HUD::draw_game_hud (cv::Mat & frame, input_system & input, bool shooting)
{
    const float crosshair_size = 50.f;
    const float mf_size_mult = 1.7f;


    eng::gfx::blit_with_alpha (frame, crosshair_->mat (),
        cv::Rect (input.mouse_pos ().x - crosshair_size / 2, input.mouse_pos ().y - crosshair_size / 2,
            crosshair_size, crosshair_size));

    if (shooting)
    {
        const float mf_size = crosshair_size * mf_size_mult;
        eng::gfx::blit_with_alpha (frame, muzzle_flash_->mat(),
            cv::Rect (input.mouse_pos ().x - mf_size / 2, input.mouse_pos ().y - mf_size / 2,
                mf_size, mf_size));
    }
}

void HUD::draw_debug_hud (cv::Mat &frame, float fps, input_system & input)
{
    using Key = eng::core::platform::Key;

    /// FPS
    char buf[64];
    std::snprintf(buf, sizeof(buf), "FPS: %.1f", fps);
    cv::putText (frame, buf, {10, 25}, cv::FONT_HERSHEY_SIMPLEX,
        0.7, cv::Scalar(255, 255, 255), 2, cv::LINE_AA);

    /// KEYS
    cv::Point base (10, frame.rows - 100);
    draw_key (frame, base + cv::Point(40, 0), "W", input.is_down (Key::W));
    draw_key (frame, base + cv::Point(0, 40), "A", input.is_down (Key::A));
    draw_key (frame, base + cv::Point(40, 40), "S", input.is_down (Key::S));
    draw_key (frame, base + cv::Point(80, 40), "D", input.is_down (Key::D));

    // cv::drawMarker (frame, input.mouse_pos (), {255, 255, 255}, 12, 2, cv::LINE_AA);
}

void HUD::draw_key (cv::Mat &frame, cv::Point pos, const char * label, bool is_down)
{
    cv::Rect r (pos.x, pos.y, 36, 36);
    cv::Scalar bg = is_down ? cv::Scalar(80, 180, 80) : cv::Scalar(60, 60, 60);

    cv::rectangle (frame, r, bg, cv::FILLED, cv::LINE_AA);
    cv::rectangle (frame, r, {180, 180, 180}, 1, cv::LINE_AA);

    int baseline = 0;
    cv::Size size = cv::getTextSize (label, cv::FONT_HERSHEY_SIMPLEX, 0.5, 1, &baseline);
    cv::Point tp (r.x + (r.width - size.width) / 2, r.y + (r.height - size.height) / 2 + 5);
    cv::putText (frame, label, tp, cv::FONT_HERSHEY_SIMPLEX, 0.5, {230, 230, 230}, 1, cv::LINE_AA);
}

static bool project_point (const eng::core::math::mat4 & view, const eng::core::math::mat4 & projection,
                           const cv::Size & screen, const eng::core::math::vec3 & p,
                           cv::Point2f & out)
{
    eng::core::math::mat4 vp = eng::core::math::mat4::mul (projection, view);
    float w;
    eng::core::math::vec3 clip = vp.transform_point (p, w);
    if (std::fabs (w) < min_for_division) return false;

    float inv_w = 1.f / w;
    float ndc_x = clip.x * inv_w;
    float ndc_y = clip.y * inv_w;

    float x = ( ndc_x * 0.5f + 0.5f) * screen.width;
    float y = (-ndc_y * 0.5f + 0.5f) * screen.height;
    out = {x, y};
    return true;
}

void HUD::draw_axes_gizmo (cv::Mat &frame, const cv::Size &screen,
                           const eng::gfx::camera &cam,
                           int size_px, int margin)
{
    const float anchor_dist = 1.0f;
    const float axis_len_w  = 0.5f;
    const float max_pix_len = static_cast<int> (std::round (size_px * 0.45f));

    const cv::Point gizmo_center (screen.width - margin - size_px / 2,
                                  screen.height - margin - size_px / 2);

    const eng::core::math::vec3 eye = cam.pos ();
    const eng::core::math::vec3 fwd = cam.forward ();
    const eng::core::math::vec3 anchor_w = eye + fwd * anchor_dist;

    const eng::core::math::vec3 xw {axis_len_w, 0, 0};
    const eng::core::math::vec3 yw {0, axis_len_w, 0};
    const eng::core::math::vec3 zw {0, 0, -axis_len_w};

    cv::Point2f o2d, x2d, y2d, z2d;
    if (!project_point (cam.view (), cam.projection (), screen, anchor_w, o2d)) return;

    bool okx = project_point (cam.view (), cam.projection (), screen, anchor_w + xw, x2d);
    bool oky = project_point (cam.view (), cam.projection (), screen, anchor_w + yw, y2d);
    bool okz = project_point (cam.view (), cam.projection (), screen, anchor_w + zw, z2d);

    // вектора направлений в пикселях (без нормализации)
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
