#ifndef GAME_H
#define GAME_H

#include "game_director.h"
#include "game/HUD.h"
#include "entities/billboard.h"

#include "platform/window.h"
#include "platform/input.h"

#include "gfx/camera.h"
#include "entities/cube.h"
#include "gfx/renderer.h"
#include "gfx/texture_manager.h"
#include "scene/scene.h"

class game_t
{
    using window_t = eng::core::platform::window;
    using input_system = eng::core::platform::input_system;
    using texture = eng::gfx::texture;
    using camera = eng::gfx::camera;
    using renderer = eng::gfx::renderer;
    using quad = eng::gfx::quad;
    using cube = eng::scene::cube;
    using billboard = eng::scene::billboard;

    cv::Size screen_ {1280, 720};
    HUD hud_;

    camera camera_;
    float cam_yaw_{0}, cam_pitch_{0};
    eng::core::math::vec3 cam_pos {0.f, 0.5f, 2.2f};

    std::unique_ptr<renderer> renderer_ {nullptr};

    eng::scene::scene scene_;
    std::unique_ptr<game_director> director_ {nullptr};

    quad quad_;
    quad floor_;
    std::unique_ptr<cube> cube_; float cube_angle_ {};

    std::shared_ptr<eng::gfx::texture_manager> texture_manager_;
    std::shared_ptr<texture> bricks_;
    std::shared_ptr<texture> planks_;
    std::shared_ptr<texture> base_enemy_;
    eng::gfx::material mat_bricks_, mat_planks_, mat_base_enemy;

    float mouse_sensitivity_{0.0025f};
    float move_speed_{2.5f};

    int score_{0};

    void draw_centered_sprite (cv::Mat & frame, const texture & texture, float scale = 1.);
    void load_textures ();
    void init_scene ();
    void setup_camera ();
    void init_director ();
public:
    void init   (window_t & window);
    void render (cv::Mat & frame, float fps, input_system & input);
    void update (float dt, input_system & input);
};

#endif // GAME_H