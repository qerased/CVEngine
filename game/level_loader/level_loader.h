#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H
#include <fstream>
#include <memory>
#include <vector>

#include "keywords_helper.h"
#include "game/encounter.h"
#include "gfx/texture_manager.h"
#include "scene/rail_path.h"
#include "scene/entities/simple_quad.h"
#include "ui/button.h"

struct level_data
{
    std::vector<std::unique_ptr<eng::scene::entity>> geometry_;
    eng::scene::rail_path path_;
    std::vector<std::shared_ptr<encounter>> encounters_;
    std::vector<eng::ui::button> buttons_;
    bool is_menu_ {false};
};

struct level_loader
{
    static level_data load (const std::string filepath,
                            std::shared_ptr<eng::gfx::texture_manager> & texture_manager)
    {
        using KV = std::unordered_map<std::string, std::string>;

        level_data data;

        std::ifstream f (filepath);
        if (!f)
        {
            eng::scene::waypoint a {eng::core::math::vec3{0, 0, 0}, 0, 0, 0, 0};
            data.path_.add (a);
            return data;
        }

        struct pending_enemy
        {
            int at{-1};
            eng::core::math::vec3 pos{0, 0, 0};
            float w{1.f}, h{1.f};
            enemy_config cfg;
            eng::gfx::material mat;
        };
        std::vector<pending_enemy> enemies;

        int skip_waves = 0;
        std::string line;
        while (std::getline (f, line))
        {
            line = kv_helper::trim (line);
            if (line.empty () || line[0] == '#') continue;

            std::stringstream ss (line);
            std::string cmd;
            ss >> cmd;

            if (cmd == "wp")
            {
                KV kv = kv_helper::parse_kv (ss);
                eng::scene::waypoint w;

                w.pos = eng::core::math::vec3{
                    kv_helper::getf (kv, "x", 0),
                    kv_helper::getf (kv, "y", 0),
                    kv_helper::getf (kv, "z", 0)
                };

                w.yaw = kv_helper::getf (kv, "yaw", 0);
                w.pitch = kv_helper::getf (kv, "pitch", 0);
                w.speed = kv_helper::getf (kv, "speed", 1.f);
                w.hold_time = kv_helper::getf (kv, "hold_time", 0.1f);
                data.path_.add (w);
            }
            else if (cmd == "enemy")
            {
                KV kv = kv_helper::parse_kv (ss);
                pending_enemy e;
                e.pos = eng::core::math::vec3{
                    kv_helper::getf (kv, "x", 0),
                    kv_helper::getf (kv, "y", 0),
                    kv_helper::getf (kv, "z", 0)
                };

                e.w = kv_helper::getf (kv, "w", 1);
                e.h = kv_helper::getf (kv, "h", 1);
                e.at = kv_helper::getf (kv, "at", 1);

                e.cfg.popup_time   = kv_helper::getf (kv, "popup_time", 0.35f);
                e.cfg.exposed_time = kv_helper::getf (kv, "exposed_time", 2.f);
                e.cfg.hide_time    = kv_helper::getf (kv, "hide_time", 0.23f);
                e.cfg.hp = kv_helper::geti (kv, "hp", 3);
                e.cfg.score_on_kill = kv_helper::geti (kv, "score_on_kill", 100);

                e.cfg.pop_direction = eng::core::math::vec3
                {
                  kv_helper::getf (kv, "popx", 0),
                    kv_helper::getf (kv, "popy", 1.2),
                    kv_helper::getf (kv, "popz", 0),
                };

                std::string tex = kv_helper::gets (kv, "tex", "base_enemy.png");
                e.mat = eng::gfx::material::single (texture_manager->load (std::string (RES_DIR) + tex));

                enemies.push_back (e);
            }
            else if (cmd == "quad")
            {
                KV kv = kv_helper::parse_kv (ss);
                eng::core::math::vec3 pos {
                    kv_helper::getf (kv, "x", 0.f),
                    kv_helper::getf (kv, "y", 0.f),
                    kv_helper::getf (kv, "z", 0.f)
                };
                eng::core::math::vec3 scale {
                    kv_helper::getf (kv, "w", 1.f),
                    kv_helper::getf (kv, "h", 1.f),
                    1.f
                };

                float yaw = kv_helper::getf (kv, "yaw", 0);
                float pitch = kv_helper::getf (kv, "pitch", 0);
                std::string axis = kv_helper::gets (kv, "axis", "xy");
                eng::core::math::vec3 rotation
                {
                    axis == "xz" ? -static_cast<float> (M_PI) / 2.f : 0.f,
                    yaw + (axis == "yz" ? +static_cast<float> (M_PI) / 2.f : 0.f),
                    pitch,
                };

                eng::scene::transform tr {pos, rotation, scale};


                std::string tex = kv_helper::gets (kv, "tex", "Bricks.jpg");
                eng::gfx::material mat =
                    eng::gfx::material::single (texture_manager->load (std::string (RES_DIR) + tex));

                auto ent =
                    eng::scene::entity::make<eng::scene::simple_quad> ("quad", mat, tr);
                data.geometry_.push_back (std::move (ent));
            }
            else if (cmd == "btn")
            {
                KV kv = kv_helper::parse_kv (ss);

                int x = kv_helper::geti (kv, "x", 0);
                int y = kv_helper::geti (kv, "y", 0);
                int w = kv_helper::geti (kv, "w", 1);
                int h = kv_helper::geti (kv, "h", 1);

                int act = kv_helper::geti (kv, "act", 1);
                float scale = kv_helper::getf (kv, "scale", 1.f);

                std::string text = kv_helper::gets (kv, "text", "text");

                eng::ui::button btn ({x, y, w, h}, text);
                btn.set_enabled (!!act);
                btn.scale_ = scale;

                std::string action = kv_helper::gets (kv, "action", "quit");
                btn.set_description (action);

                data.buttons_.push_back (btn);
            }
            else if (cmd == "params")
            {
                KV kv = kv_helper::parse_kv (ss);
                bool is_menu = kv_helper::geti (kv, "mode_menu", 0);
                data.is_menu_ = !!is_menu;

                skip_waves = kv_helper::geti (kv, "skip_waves", 0);
            }
        }

        data.encounters_.resize (std::max (1, data.path_.count ()));
        for (auto & e : data.encounters_)
            if (!e) e = std::make_shared<encounter>("");

        for (auto & e : enemies)
        {
            int wp_i = e.at;
            if (wp_i < 0 || wp_i >= data.path_.count ())
                wp_i = data.path_.count () - 1;

            if (wp_i <= skip_waves)
                continue;

            eng::scene::transform tr = {
                e.pos,
                eng::core::math::vec3 {}, /// it is billboard so it will be always rotated
                eng::core::math::vec3 {e.w, e.h, 1.}
            };

            auto enemy = eng::scene::entity::make<enemy_entity> ("enemy", e.mat, tr, e.cfg);
            data.encounters_[wp_i]->add_enemy (enemy.get ());
            data.geometry_.push_back (std::move (enemy)); /// TODO: i dont like it
        }

        return data;
    }
};

#endif // LEVEL_LOADER_H