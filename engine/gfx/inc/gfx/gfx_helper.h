#ifndef GFX_HELPER_H
#define GFX_HELPER_H

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

namespace eng::gfx
{

inline void blit_with_alpha (cv::Mat& frame, const cv::Mat& src, const cv::Rect& dst_rect)
{
    if (src.empty ()) return;

    cv::Rect bounds (0, 0, frame.cols, frame.rows);
    cv::Rect roi = dst_rect & bounds;
    if (roi.empty ()) return;

    float sx = static_cast<float> (src.cols) / dst_rect.width;
    float sy = static_cast<float> (src.rows) / dst_rect.height;

    cv::Rect srcR (
        static_cast<int> ((roi.x - dst_rect.x) * sx),
        static_cast<int> ((roi.y - dst_rect.y) * sy),
        static_cast<int> (roi.width * sx),
        static_cast<int> (roi.height * sy)
    );
    srcR &= cv::Rect(0, 0, src.cols, src.rows);
    if (srcR.empty ()) return;

    cv::Mat srcCut = src (srcR);
    cv::Mat srcResized;
    cv::resize (srcCut, srcResized, roi.size (), 0, 0, cv::INTER_NEAREST);

    cv::Mat srcBGR;
    cv::Mat mask;

    if (srcResized.channels() == 4)
    {
        std::vector<cv::Mat> ch;
        cv::split (srcResized, ch);
        cv::threshold (ch[3], mask, 0, 255, cv::THRESH_BINARY);
        cv::merge (std::vector<cv::Mat>{ch[0], ch[1], ch[2]}, srcBGR);
    }
    else if (srcResized.channels() == 3)
    {
        srcBGR = srcResized;
        mask = cv::Mat(roi.size(), CV_8UC1, cv::Scalar(255));
    }
    else return;

    if (srcBGR.depth () != CV_8U)
        srcBGR.convertTo (srcBGR, CV_8UC3);

    cv::Mat dstROI = frame (roi);
    srcBGR.copyTo (dstROI, mask);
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

    cv::Mat rotated (bbox.size (), CV_8UC4, cv::Scalar (0, 0, 0));
    cv::warpAffine(src, rotated, rot, bbox.size(),
                   cv::INTER_LINEAR, cv::BORDER_TRANSPARENT);

    blit_with_alpha(frame, rotated, dst_rect);
}

}

#endif // GFX_HELPER_H