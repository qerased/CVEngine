#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H
#include <fstream>
#include <memory>
#include <vector>

#include "keywords_helper.h"
#include "game/encounter.h"
#include "gfx/texture_manager.h"
#include "scene/rail_path.h"
#include "scene/scene.h"
#include "scene/entities/simple_quad.h"
#include "scene/inc/scene/rail_path.h"

struct level_data
{
    std::vector<eng::scene::simple_quad> quads_;
    eng::scene::rail_path path_;
    std::vector<std::shared_ptr<encounter>> encounters_;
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
        }

        return data;
    }
};

#endif // LEVEL_LOADER_H