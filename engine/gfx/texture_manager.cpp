#include "inc/gfx/texture_manager.h"
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

namespace eng::gfx
{

std::shared_ptr<texture> texture_manager::load (std::string const & path)
{
    auto it = cache_.find (path);
    if (it != cache_.end ()) return it->second;

    cv::Mat image = cv::imread (path, cv::IMREAD_UNCHANGED);
    if (image.empty ()) return nullptr;

    if (image.channels () == 1)
        cv::cvtColor (image, image, cv::COLOR_GRAY2BGR);

    auto tex = std::make_shared<texture> (image);
    cache_.emplace (path, tex);
    return tex;
}

void texture_manager::clear ()
{
    cache_.clear ();
}

}
