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

void HUD::draw_game_hud (cv::Mat & frame, input_system & input, bool shooting, const int current_enemy_hp)
{
    const float crosshair_size = 50.f;
    const float mf_size_mult = 1.7f;


    eng::gfx::blit_with_alpha (frame, crosshair_->mat (),
        cv::Rect (input.mouse_pos ().x - crosshair_size / 2, input.mouse_pos ().y - crosshair_size / 2,
            crosshair_size, crosshair_size));

    if (shooting)
    {
        const float mf_size = crosshair_size * mf_size_mult;
        eng::gfx::blit_with_alpha_rot (frame, muzzle_flash_->mat(),
            cv::Rect (input.mouse_pos ().x - mf_size / 2, input.mouse_pos ().y - mf_size / 2,
                mf_size, mf_size), rand () % 360);
    }

    if (current_enemy_hp > 0)
    {
        char buf[64];
        std::snprintf (buf, sizeof (buf), "ENEMY HP: %d", current_enemy_hp);

        int baseline = 0;
        cv::Size textSize = cv::getTextSize (buf, cv::FONT_HERSHEY_SIMPLEX, 0.7, 2, &baseline);

        int x = (frame.cols - textSize.width) / 2;
        int y = textSize.height + 10;

        cv::putText (frame, buf, cv::Point(x, y),
                    cv::FONT_HERSHEY_SIMPLEX, 0.7,
                    cv::Scalar (255, 255, 255), 2, cv::LINE_AA);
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

    return;
    /// KEYS
    cv::Point base (10, frame.rows - 100);
    draw_key (frame, base + cv::Point(40, 0), "W", input.is_down (Key::W));
    draw_key (frame, base + cv::Point(0, 40), "A", input.is_down (Key::A));
    draw_key (frame, base + cv::Point(40, 40), "S", input.is_down (Key::S));
    draw_key (frame, base + cv::Point(80, 40), "D", input.is_down (Key::D));

    cv::drawMarker (frame, input.mouse_pos (), {255, 255, 255}, 12, 2, cv::LINE_AA);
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

void HUD::draw_score (cv::Mat &frame, int score)
{
    const int pad = 14;
    const double scale = 0.8;
    const int thickness = 2;

    auto format_score = [](int score, int width)
    {
        char buf[32];
        std::snprintf (buf, sizeof (buf), "%0*d", width, std::max (0, score));
        return std::string (buf);
    };

    std::string text = "SCORE: " + format_score (score, 5);

    int baseline = 0;
    cv::Size sz = cv::getTextSize (text, cv::FONT_HERSHEY_SIMPLEX,
        scale, thickness, &baseline);

    cv::Point origin (frame.cols - pad - sz.width, pad + sz.height);

    cv::Rect bg (origin.x - 8, origin.y - sz.height - 6, sz.width + 16, sz.height + 14);
    cv::rectangle (frame, bg, cv::Scalar (120, 120, 120), cv::FILLED, cv::LINE_AA);
    cv::rectangle (frame, bg, cv::Scalar (160, 160, 160), 1, cv::LINE_AA);

    cv::putText (frame, text, origin, cv::FONT_HERSHEY_SIMPLEX, scale,
        cv::Scalar (30, 30, 30), thickness, cv::LINE_AA);
}

void HUD::draw_results (cv::Mat & frame, std::string level_name, int score)
{
    cv::Mat overlay;
    frame.copyTo (overlay);
    cv::rectangle (overlay, cv::Rect (0, 0, frame.cols, frame.rows),
                  cv::Scalar (0, 0, 0), cv::FILLED);
    cv::addWeighted (overlay, 0.5, frame, 0.5, 0.0, frame);

    const double scale_title = 1.4;
    const double scale_sub   = 1.0;
    const int    thick       = 2;
    const cv::Scalar col_title(255, 255, 255);
    const cv::Scalar col_score(60, 200, 60);

    const std::string title = "LEVEL COMPLETED!";
    const std::string level = "Level: " + level_name;
    char buf[64];
    std::snprintf(buf, sizeof (buf), "Score: %06d", score);
    const std::string score_str = buf;

    int cx = frame.cols / 2;
    int cy = frame.rows / 2;

    auto draw_centered = [&] (const std::string &text, int y, double scale,
                              const cv::Scalar &color)
    {
        int baseline = 0;
        cv::Size sz = cv::getTextSize (text, cv::FONT_HERSHEY_SIMPLEX, scale, thick, &baseline);
        cv::Point origin (cx - sz.width / 2, y + sz.height / 2);
        cv::putText (frame, text, origin, cv::FONT_HERSHEY_SIMPLEX,
                    scale, color, thick, cv::LINE_AA);
    };

    draw_centered (title, cy - 40, scale_title, col_title);
    draw_centered (level, cy + 20, scale_sub, col_title);
    draw_centered (score_str, cy + 80, scale_sub, col_score);

    const std::string cont = "Press [ESC] to continue";
    draw_centered (cont, frame.rows - 60, 0.6, cv::Scalar (180, 180, 180));
}