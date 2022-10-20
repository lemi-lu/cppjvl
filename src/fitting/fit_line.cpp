#include "fitting.h"
#include "ransac_line2d.h"
#include <opencv2/imgproc.hpp>
using namespace jvl;


FitLine::Result FitLine::run(const std::vector<Point> &pts) {
    sac::ransacModelLine2D line2D;
    line2D.randSeed(m_fit_param.rand_seed);
    line2D.setDistanceThreshold(m_fit_param.distance_threshold);
    if (m_fit_param.max_num_iterations > 0) {
        line2D.setMaxIterations(m_fit_param.max_num_iterations);
    }

    std::vector<int> inliers;

    std::vector<sac::Point2D> pCloud2D;
    pCloud2D.reserve(pts.size());
    for (auto pt: pts) {
        pCloud2D.push_back(sac::Point2D(pt.x, pt.y));
    }

    FitLine::Result res;
    if (pCloud2D.size() >= 2) {
        line2D.setInputCloud(pCloud2D);
        if (line2D.computeModel()) {
            line2D.getInliers(inliers);

            double score = 1.0 * inliers.size() / pts.size();
            score = std::min(score, 1.0);
            res.score = score;
            if (score >= m_fit_param.min_score) {
                cv::Vec4f line;
                std::vector<cv::Point2f> inlier_pts;
                inlier_pts.reserve(inliers.size());
                res.used_idxs.reserve(inliers.size());
                for (auto i: inliers) {
                    cv::Point2f pt;
                    pt.x = pts[i].x;
                    pt.y = pts[i].y;
                    inlier_pts.push_back(pt);
                    res.used_idxs.push_back(i);
                }
                cv::fitLine(inlier_pts, line, cv::DIST_L2, 0, 0.01, 0.01);
                double k = line[1] / line[0];
                double b = line[3] - k * line[2];

                Line _line(0, b, 10000000, 10000000 * k + b);

                Point foot_start = _line.foot_point(pts[inliers[0]]);
                Point foot_end = _line.foot_point(pts[inliers[inliers.size()-1]]);

                res.line.x_begin = foot_start.x;
                res.line.y_begin = foot_start.y;
                res.line.x_end = foot_end.x;
                res.line.y_end = foot_end.y;
            }
        }
    }
    return res; 
}
