#ifndef GFX_HELPER_H
#define GFX_HELPER_H

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

namespace eng::gfx
{

inline void blit_with_alpha (cv::Mat& frame, const cv::Mat& src, const cv::Rect& dst_rect)
{
    if (src.empty ()) return;

    cv::Rect bounds (0,0, frame.cols, frame.rows);
    cv::Rect roi = dst_rect & bounds;
    if (roi.empty ()) return;

    float sx = static_cast<float> (src.cols) / dst_rect.width;
    float sy = static_cast<float> (src.rows) / dst_rect.height;

    cv::Rect cr (static_cast<int> ((roi.x - dst_rect.x) * sx),
                static_cast<int> ((roi.y - dst_rect.y) * sy),
                static_cast<int> (roi.width * sx),
                static_cast<int> (roi.height * sy));

    cr &= cv::Rect (0,0, src.cols, src.rows);
    if (cr.empty ()) return;

    std::vector<cv::Mat> s(4);
    cv::split(src(cr), s);
    for (int i = 0; i < 3; i++)
        s[i].convertTo(s[i], CV_32F, 1.0/255.0);
    s[3].convertTo(s[3], CV_32F, 1.0/255.0);

    /// premult alpha
    for (int i = 0; i < 3; i++)
        s[i] = s[i].mul (s[3]);

    for (int i = 0; i < 4; i++)
        if (s[i].size () != roi.size ())
            cv::resize (s[i], s[i], roi.size (), 0, 0, cv::INTER_LINEAR);

    cv::Mat dstROI = frame (roi);

    if (dstROI.channels() == 3)
    {
        cv::Mat dstf;
        dstROI.convertTo (dstf, CV_32FC3, 1.0/255.0);

        std::vector<cv::Mat> d(3);
        cv::split (dstf, d);
        cv::Mat invA = 1. - s[3];
        for (int i = 0; i < 3; i++)
            d[i] = d[i].mul(invA) + s[i];

        cv::merge (d, dstf);
        dstf.convertTo (dstROI, CV_8UC3, 255.0);
    }
    else
    {
        std::vector<cv::Mat> d(4);
        cv::split(dstROI, d);

        for (int i = 0; i < 4; i++)
            d[i].convertTo (d[i], CV_32F, 1.0/255.0);

        cv::Mat invA = 1. - s[3];
        for (int i = 0; i < 3; i++)
            d[i] = d[i].mul (invA) + s[i];

        d[3] = d[3].mul (invA) + s[3];

        for (int i = 0; i < 4; i++)
            d[i].convertTo (d[i], CV_8U, 255.0);

        cv::merge(d, dstROI);
    }
}

inline void blit_with_alpha_rot(cv::Mat& frame,
                                const cv::Mat& src,
                                const cv::Rect& dst_rect,
                                float angle_deg)
{
    if (src.empty()) return;

    cv::Point2f center(src.cols / 2.f, src.rows / 2.f);

    cv::Mat rot = cv::getRotationMatrix2D(center, angle_deg, 1.0);

    cv::Rect bbox = cv::RotatedRect(center, src.size(), angle_deg).boundingRect();

    rot.at<double>(0,2) += bbox.width/2.0 - center.x;
    rot.at<double>(1,2) += bbox.height/2.0 - center.y;

    cv::Mat rotated;
    cv::warpAffine(src, rotated, rot, bbox.size(),
                   cv::INTER_LINEAR, cv::BORDER_TRANSPARENT);

    blit_with_alpha(frame, rotated, dst_rect);
}

}

#endif // GFX_HELPER_H