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