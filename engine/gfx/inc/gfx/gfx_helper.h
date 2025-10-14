#ifndef GFX_HELPER_H
#define GFX_HELPER_H

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

namespace eng::gfx
{

void blit_with_alpha (cv::Mat & frame, const cv::Mat & src, const cv::Rect& dst_rect)
{
    if (src.empty ()) return;

    /// build target rect on a frame
    cv::Rect full (0, 0, frame.cols, frame.rows);
    cv::Rect domain = dst_rect & full;
    if (domain.width <= 0 || domain.height <= 0) return;

    /// crop src to fit inside domain
    float sx = static_cast<float> (src.cols) / dst_rect.width;
    float sy = static_cast<float> (src.rows) / dst_rect.height;
    cv::Rect cr(
        static_cast<int> ((domain.x - dst_rect.x) * sx),
        static_cast<int> ((domain.y - dst_rect.y) * sy),
        static_cast<int> (domain.width * sx),
        static_cast<int> (domain.height * sy)
        );
    cv::Mat src_cropped = src (cr);

    /// resize src to fit in domain
    cv::Mat src_resized;
    if (src_cropped.size () != domain.size ())
      cv::resize (src_cropped, src_resized, domain.size (), 0, 0, cv::INTER_LINEAR);
    else
      src_resized = src_cropped;

    /// alpha case
    if (src_resized.channels () == 4)
    {
        std::vector<cv::Mat> channels;
        cv::split (src_resized, channels);
        cv::Mat bgr, alpha;
        cv::merge (std::vector<cv::Mat>{channels[0], channels[1], channels[2]}, bgr);
        alpha = channels[3];

        /// alpha -> [0..1]
        cv::Mat alpha_f;
        alpha.convertTo (alpha_f, CV_32FC1, 1. / 255.);

        cv::Mat dst_ROI = frame (domain);

        cv::Mat bgr_f, dst_f;
        bgr.convertTo (bgr_f, CV_32FC3, 1. / 255.);
        dst_ROI.convertTo (dst_f, CV_32FC3, 1. / 255.);

        cv::Mat alpha3;
        cv::Mat alpha3_ch[] = {alpha_f, alpha_f, alpha_f};
        cv::merge (alpha3_ch, 3, alpha3);

        cv::Mat out = bgr_f.mul (alpha3) + dst_f.mul (1. - alpha3);
        out.convertTo (dst_ROI, CV_8UC3, 255);
    }
    else
    {
        src_resized.copyTo (frame (domain));
    }


}

}
#endif // GFX_HELPER_H