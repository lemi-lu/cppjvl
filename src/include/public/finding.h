#pragma once

#include <iostream>
#include <vector>
#include <opencv2/core/core.hpp>
#include "geometry.h"
#include "fitting.h"

namespace jvl {

class FindBase {
public:
    FindBase();

    struct EdgeParam {
        enum Select {
            SelectAll = 0,
            SelectFirst,
            SelectLast,
        };

        enum Transition {
            TransitionAll = 0,
            TransitionPositive,
            TransitionNegative
        };

        enum Interpolation {
            InterpolationNearestNeighbor = 0,
            InterpolationBicubic,
            InterpolationBilinear,
        };

        double sigma = 1.0;
        double threshold = 30.0;
        Select select = SelectFirst;
        Transition transition = TransitionAll;
        Interpolation interpolation = InterpolationNearestNeighbor;
    };

    struct EdgePoint {
        double x;
        double y;
        double amplitude;
        bool used;
    };

    struct ResultBase {
        bool find;
        double score;
        std::vector<EdgePoint> edges;
    };

    void set_align(const ReferenceSystem &align) {
        m_align = align;
    };

    void set_edge_param(const EdgeParam &edge_param) {
        m_edge_param = edge_param;
    };

    void _detect_edges(const cv::Mat &img, std::vector<EdgePoint> &used_edges);
    std::vector<EdgePoint> _find_points(const cv::Mat &img, const RotRect &region);

    ReferenceSystem m_align;
    EdgeParam m_edge_param;

    std::vector<RotRect> regions;
};

class FindPoint: public FindBase {
public:
    FindPoint();

    struct Result {
        std::vector<EdgePoint> edges;
    };

    void set_shape_param(const RotRect &region);

    Result run(const cv::Mat &img);
};

class FindLine: public FindBase {
public:
    FindLine();

    struct ShapeParam {
        Line line;
        double length1 = 30.0;
        double length2 = 10.0;
        int num_measures = 6;
    };

    struct Result: public ResultBase {
        Line line;
    };

    void set_fit_param(const FitParam &fit_param) {
        m_fit_param = fit_param;
    };

    void set_shape_param(const ShapeParam &param);
    Result run(const cv::Mat &img);

    ShapeParam m_param;
    FitParam m_fit_param;

private:
    void _update_measure_regions();
};

class FindCircle: public FindBase {
public:
    FindCircle();

    struct ShapeParam {
        Arc arc;
        double length1 = 30.0;
        double length2 = 10.0;
        int num_measures = 6;
    };

    struct Result: public ResultBase {
        Circle circle;
    };

    void set_fit_param(const FitParam &fit_param) {
        m_fit_param = fit_param;
    };

    void set_shape_param(const ShapeParam &param);
    Result run(const cv::Mat &img);

    ShapeParam m_param;
    FitParam m_fit_param;

private:
    void _update_measure_regions();
};

};
