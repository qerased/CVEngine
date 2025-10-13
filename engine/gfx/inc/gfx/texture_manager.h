#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include "texture.h"

namespace eng::gfx
{
    class texture_manager
    {
        std::unordered_map<std::string, std::shared_ptr<texture>> cache_;
    public:
        /// full path or RES_DIR + "..."
        std::shared_ptr<texture> load (std::string const & path);

        void clear ();
    };
}

#endif // TEXTURE_MANAGER_H