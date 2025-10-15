#ifndef MATERIAL_H
#define MATERIAL_H
#include <memory>

#include "texture.h"

namespace eng::gfx
{
    enum class texture_mode
    {
        single,
        tiling
    };

    struct material
    {
        std::shared_ptr<texture> texture_;
        texture_mode mode {texture_mode::single};
        int reps_x{1};
        int reps_y{1};

        static material single (std::shared_ptr<texture> tex)
        {
            material m;
            m.texture_ = std::move (tex);
            m.mode = texture_mode::single;
            m.reps_x = 1;
            m.reps_y = 1;
            return m;
        }

        static material tiled (std::shared_ptr<texture> tex, int rx, int ry)
        {
            material m;
            m.texture_ = std::move (tex);
            m.mode = texture_mode::tiling;
            m.reps_x = std::max (1, rx);
            m.reps_y = std::max (1, ry);
            return m;
        }
    };
}

#endif // MATERIAL_H