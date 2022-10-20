#include "fitting.h"
#include "ransac_circle2d.h"
#include <opencv2/imgproc.hpp>
using namespace jvl;

int _fit_circle(const std::vector<cv::Point2f> &pts, double *cx, double *cy, double *radius) {
    if (pts.size() < 3) {
        return -2;
    }

    int N = pts.size();
    float sum_x = 0.0;
    float sum_y = 0.0;
    float sum_x2 = 0.0;
    float sum_y2 = 0.0;
    float sum_x3 = 0.0;
    float sum_y3 = 0.0;
    float sum_xy = 0.0;
    float sum_x1y2 = 0.0;
    float sum_x2y1 = 0.0;

    for (int i=0; i < (int)pts.size(); ++i) {
        float x = pts[i].x;
        float y = pts[i].y;
        float x2 = x * x;
        float y2 = y * y;
        sum_x += x;
        sum_y += y;
        sum_x2 += x2;
        sum_y2 += y2;
        sum_x3 += x2 * x;
        sum_y3 += y2 * y;
        sum_xy += x * y;
        sum_x1y2 += x * y2;
        sum_x2y1 += x2 * y;
    }

    float C = N * sum_x2 - sum_x * sum_x;
    float D = N * sum_xy - sum_x * sum_y;
    float E = N * sum_x3 + N * sum_x1y2 - (sum_x2 + sum_y2) * sum_x;
    float G = N * sum_y2 - sum_y * sum_y;
    float H = N * sum_x2y1 + N * sum_y3 - (sum_x2 + sum_y2) * sum_y;
    if (C * G - D * D == 0) {
        return -3;
    }

    float a = (H * D - E * G) / (C * G - D * D);
    float b = (H * C - E * D) / (D * D - G * C);
    float c = -(a * sum_x + b * sum_y + sum_x2 + sum_y2) / N;

    *cx = a / (-2);
    *cy = b / (-2);
    *radius = sqrt(a * a + b * b - 4 * c) / 2;
    return 0;
}

FitCircle::Result FitCircle::run(const std::vector<Point> &pts) {
    sac::ransacModelCircle2D cir2D;
    cir2D.randSeed(m_fit_param.rand_seed);
    cir2D.setDistanceThreshold(m_fit_param.distance_threshold);
    if (m_fit_param.max_num_iterations > 0) {
        cir2D.setMaxIterations(m_fit_param.max_num_iterations);
    }

    std::vector<int> inliers;

    std::vector<sac::Point2D> pCloud2D;
    pCloud2D.reserve(pts.size());
    for (auto pt: pts) {
        pCloud2D.push_back(sac::Point2D(pt.x, pt.y));
    }

    FitCircle::Result res;
    if (pCloud2D.size() >= 3) {
        cir2D.setInputCloud(pCloud2D);
        if (cir2D.computeModel()) {
            cir2D.getInliers(inliers);

            double score = 1.0 * inliers.size() / pts.size();
            score = std::min(score, 1.0);
            res.score = score;
            if (score >= m_fit_param.min_score) {
                std::vector <cv::Point2f> inlier_pts;
                inlier_pts.reserve(inliers.size());
                for (auto i: inliers) {
                    cv::Point2f pt;
                    pt.x = pts[i].x;
                    pt.y = pts[i].y;
                    inlier_pts.push_back(pt);
                    res.used_idxs.push_back(i);
                }

                _fit_circle(inlier_pts, &res.circle.x, &res.circle.y, &res.circle.radius);
            }
        }
    }

    return res;
}
