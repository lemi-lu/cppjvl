#include "license.h"
#include "finding.h"
using namespace jvl;

Point Point::rot(double angle, const Point &center) {
    Point out;
    out.x = std::cos(angle) * x - std::sin(angle) * y + center.x;
    out.y = std::sin(angle) * x + std::cos(angle) * y + center.y;
    return out;
}

double Line::length() const {
    return cv::norm(cv::Point2f(x_begin, y_begin) - cv::Point2f(x_end, y_end));
}

double Line::angle() const {
    return -atan2(y_end - y_begin, x_end - x_begin);
}

Point Line::foot_point(const Point &pt) const {
    double a = -((x_begin - pt.x) * (x_end - x_begin) + (y_begin - pt.y) * (y_end - y_begin));
    double b = pow((x_end - x_begin), 2) + pow((y_end - y_begin), 2);
    double k = a / b;

    Point foot_pt;
    foot_pt.x = k * (x_end - x_begin) + x_begin;
    foot_pt.y = k * (y_end - y_begin) + y_begin;
    return foot_pt;
}

int Line::intersection(const Line &line, Point &pt) const {
    double ap1y = y_begin;
    double ap1x = x_begin;
    double ap2y = y_end;
    double ap2x = x_end;

    double bp1y = line.y_begin;
    double bp1x = line.x_begin;
    double bp2y = line.y_end;
    double bp2x = line.x_end;

    //Find components of the first segment
    double A1 = ap2y - ap1y;
    double B1 = ap1x - ap2x;
    double C1 = A1 * ap1x + B1 * ap1y;

    //Find the components of the second segment
    double A2 = bp2y - bp1y;
    double B2 = bp1x - bp2x;
    double C2 = A2 * bp1x + B2 * bp1y;

    double det = A1 * B2 - A2 * B1;

    double Xp = (B2 * C1 - B1 * C2);
    double Yp = (A1 * C2 - A2 * C1);

    if (det == 0) {
        pt.x = 0;
        pt.y = 0;
        if (Xp == 0 && Yp == 0) {
            return 1;
        }
        return -1;
    }

    //Calculate the points of interseption
    pt.x = Xp / det;
    pt.y = Yp / det;
    return 0;
}

double Line::distance(const Point &pt) const {
    Point ft = foot_point(pt);
    return cv::norm(cv::Point2f(pt.x, pt.y) - cv::Point2f(ft.x, ft.y));
}

std::vector<cv::Point2f> RotRect::to_pts() const {
    std::vector<cv::Point2f> pts(4);
    double a = r;
    double x1 = x - 0.5 * w;
    double y1 = y - 0.5 * h;
    double x0 = x + 0.5 * w;
    double y0 = y1;
    double x2 = x1;
    double y2 = y + 0.5 * h;
    double x3 = x0;
    double y3 = y2;
    double cos_a = cos(a);
    double sin_a = sin(a);

    double x0n = (x0 - x) * cos_a - (y0 - y) * sin_a + x;
    double y0n = (x0 - x) * sin_a + (y0 - y) * cos_a + y;

    double x1n = (x1 - x) * cos_a - (y1 - y) * sin_a + x;
    double y1n = (x1 - x) * sin_a + (y1 - y) * cos_a + y;

    double x2n = (x2 - x) * cos_a - (y2 - y) * sin_a + x;
    double y2n = (x2 - x) * sin_a + (y2 - y) * cos_a + y;

    double x3n = (x3 - x) * cos_a - (y3 - y) * sin_a + x;
    double y3n = (x3 - x) * sin_a + (y3 - y) * cos_a + y;

    pts[0].x = x1n;
    pts[0].y = y1n;
    pts[1].x = x0n;
    pts[1].y = y0n;
    pts[2].x = x3n;
    pts[2].y = y3n;
    pts[3].x = x2n;
    pts[3].y = y2n;
    return pts;
}
