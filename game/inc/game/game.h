#ifndef GAME_H
#define GAME_H

#include "game_director.h"
#include "game/HUD.h"

#include "platform/window.h"
#include "platform/input.h"

#include "gfx/camera.h"
#include "entities/cube.h"
#include "gfx/renderer.h"
#include "gfx/texture_manager.h"
#include "scene/scene.h"
#include "ui/menu.h"

enum class game_mode { menu, playing, results, exit };
enum class pending_action { none, load_scene, exit};

class game_t
{
    using window_t = eng::core::platform::window;
    using input_system = eng::core::platform::input_system;
    using texture = eng::gfx::texture;
    using camera = eng::gfx::camera;
    using renderer = eng::gfx::renderer;
    using quad = eng::gfx::quad;

    cv::Size screen_ {1280, 720};
    HUD hud_;

    game_mode mode_ = game_mode::menu;
    menu menu_;

    camera camera_;
    float cam_yaw_{0}, cam_pitch_{0};
    eng::core::math::vec3 cam_pos {0.f, 0.5f, 2.2f};

    std::unique_ptr<renderer> renderer_ {nullptr};

    eng::scene::scene scene_;
    std::unique_ptr<game_director> director_ {nullptr};

    std::shared_ptr<eng::gfx::texture_manager> texture_manager_;

    float mouse_sensitivity_{0.0025f};
    float move_speed_{2.5f};

    int score_{0};
    bool want_to_exit_{false};
    pending_action paction_ {pending_action::none};
    std::string pending_level_path_ {"levels/menu.level"};
    std::string current_level_path_ {"levels/menu.level"};

    float results_t_ {0.};
    float results_wait_time_ {1200.f};

    void setup_camera ();
    void load_scene (std::string scene_path = "levels/demo.level");
public:
    void init   (window_t & window);
    void render (cv::Mat & frame, float fps, input_system & input);
    void update (float dt, input_system & input);
    bool want_to_exit () const { return want_to_exit_; }
};

#endif // GAME_H