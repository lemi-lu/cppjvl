#pragma once
#include <opencv2/core/core.hpp>

namespace jvl {

#define PI         3.14159265358979323846
#define Rad2Deg(x) (180.0 * x / PI)
#define Deg2Rad(x) (PI * x / 180.0)

struct ReferenceSystem {
    ReferenceSystem() {}
    ReferenceSystem(double _x, double  _y, double _r):
        x(_x), y(_y), r(_r) {}
    double x = 0;
    double y = 0;
    double r = 0;
};

struct Point {
    Point() {}
    Point(double _x, double _y):
        x(_x), y(_y) {}
    Point rot(double angle, const Point &center);
    double x = 0;
    double y = 0;
};

struct Line {
    Line() {}
    Line(double _xb, double _yb, double _xe, double _ye):
        x_begin(_xb),  y_begin(_yb), x_end(_xe),  y_end(_ye) {}
    double length() const;
    double angle() const;
    Point foot_point(const Point &pt) const;
    int intersection(const Line &line, Point &pt) const;
    double distance(const Point &pt) const;
    double x_begin = 0;
    double y_begin = 0;
    double x_end = 0;
    double y_end = 0;
};

struct RotRect {
    RotRect() {}
    RotRect(double _x, double _y, double _w, double _h, double _r):
        x(_x), y(_y), w(_w), h(_h), r(_r) {}
    std::vector<cv::Point2f> to_pts() const;

    double x = 0;
    double y = 0;
    double w = 0;
    double h = 0;
    double r = 0;
};

struct Circle {
    Circle() {}
    Circle(double _x, double _y, double _radius):
        x(_x), y(_y), radius(_radius) {}
    double x = 0;
    double y = 0;
    double radius = 0;
};

struct Arc: public Circle {
    Arc() {}
    Arc(double _x, double _y, double _radius, double _start_hpi, double _end_phi):
        Circle(_x, _y, _radius), start_phi(_start_hpi), end_phi(_end_phi) {}
    enum PointOrder {
        PointOrderPositive = 0,
        PointOrderNegative
    };
    double start_phi = 0;
    double end_phi = 0;
    PointOrder point_order = PointOrderPositive;
};

};
