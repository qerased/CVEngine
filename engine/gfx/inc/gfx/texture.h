#ifndef TEXTURE_H
#define TEXTURE_H

#include <opencv2/core.hpp>

namespace eng::gfx
{

class texture
{
public:
    explicit texture (cv::Mat image) : data_ (std::move (image)) {}

    bool valid () const { return !data_.empty (); }
    bool has_alpha () const { return data_.channels () == 4; }

    int width () const { return data_.cols; }
    int height () const { return data_.rows; }
    int channels () const { return data_.channels (); }

    const cv::Mat &mat () const { return data_; }
          cv::Mat &mat ()       { return data_; }

private:
    cv::Mat data_;
};

}

#endif // TEXTURE_H