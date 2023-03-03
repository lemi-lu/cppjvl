#pragma once

#include <iostream>
#include <vector>
#include <opencv2/core/core.hpp>
#include "geometry.h"

namespace jvl {

class ShapeMatching {
public:
    ShapeMatching();
    ~ShapeMatching();

    struct TrainParam {
        double down_scale = 1.0;
        int max_features = 512;
        int num_levels = 4;
        int min_contrast = 30;
        int contrast = 60;
        double angle_start = Deg2Rad(-180);
        double angle_stop = Deg2Rad(180);
        double scale_min = 1.0;
        double scale_max = 1.0;
    };

    struct RunParam {
        int max_numbers = 1;
        int max_overlap = 0.5;
        double min_score = 0.5;
        bool use_subpixel = false;
    };

    struct Result {
        double x;
        double y;
        double angle;
        double scale;
        double score;
        cv::Mat rot_mat;
        std::vector<Point> features;
    };

    int load(const char *path);
    int save(const char *path);

    void set_train_param(const TrainParam &param);
    void set_run_param(const RunParam &param);
    int train(const cv::Mat &img, const cv::Mat &mask);

    std::vector<Result> run(const cv::Mat &img);

    TrainParam m_train_param;
    RunParam m_run_param;
    void* m_impl;
};

};
