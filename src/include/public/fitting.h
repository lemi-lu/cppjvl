#pragma once

#include <iostream>
#include <vector>
#include <opencv2/core/core.hpp>
#include "geometry.h"


namespace jvl {

struct FitParam {
    FitParam() {}
    FitParam(double _min_score, double _distance_threshold):
        min_score(_min_score), distance_threshold(_distance_threshold) {}
    double min_score = 0;
    double distance_threshold = 3.5;
    int max_num_iterations = -1;
    int rand_seed = 42;
};

class FitBase {
public:
    FitBase();

    void set_fit_param(const FitParam &fit_param) {
        m_fit_param = fit_param;
    };

    FitParam m_fit_param;
};


class FitLine: public FitBase {
public:
    FitLine() {}

    struct Result {
        double score;
        Line line;
        std::vector<unsigned int> used_idxs;
    };

    Result run(const std::vector<Point> &pts);
};


class FitCircle: public FitBase {
public:
    FitCircle() {}

    struct Result {
        double score;
        Circle circle;
        std::vector<unsigned int> used_idxs;
    };

    Result run(const std::vector<Point> &pts);
};

};
