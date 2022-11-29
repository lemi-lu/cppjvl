#include "cvbind.h"
#include "finding.h"

using namespace jvl;

namespace py = pybind11;
using namespace pybind11::literals;


PYBIND11_MODULE(libjvl, m) {
        m.doc() = "Jabil Vision Library";

        /******************************************************
        geometry
        ******************************************************/
        py::class_<ReferenceSystem> (m, "ReferenceSystem")
            .def(py::init<>())
            .def(py::init<double, double, double>())
            .def_readwrite("x", &ReferenceSystem::x)
            .def_readwrite("y", &ReferenceSystem::y)
            .def_readwrite("r", &ReferenceSystem::r);

        py::class_<Point> (m, "Point")
            .def(py::init<>())
            .def(py::init<double, double>())
            .def("rot", &Point::rot)
            .def_readwrite("x", &Point::x)
            .def_readwrite("y", &Point::y);

        py::class_<RotRect> (m, "RotRect")
            .def(py::init<>())
            .def(py::init<double, double, double, double, double>())
            .def("to_pts", &RotRect::to_pts)
            .def_readwrite("x", &RotRect::x)
            .def_readwrite("y", &RotRect::y)
            .def_readwrite("w", &RotRect::w)
            .def_readwrite("h", &RotRect::h)
            .def_readwrite("r", &RotRect::r);

        py::class_<Line> (m, "Line")
            .def(py::init<>())
            .def(py::init<double, double, double, double>())
            .def("length", &Line::length)
            .def("angle", &Line::angle)
            .def("foot_point", &Line::foot_point)
            .def("intersection", &Line::intersection)
            .def("distance", &Line::distance)
            .def_readwrite("x_begin", &Line::x_begin)
            .def_readwrite("y_begin", &Line::y_begin)
            .def_readwrite("x_end", &Line::x_end)
            .def_readwrite("y_end", &Line::y_end);

        py::class_<Circle> _circle(m, "Circle");
        _circle.def(py::init<>());
        _circle.def(py::init<double, double, double>());
        _circle.def_readwrite("x", &Circle::x);
        _circle.def_readwrite("y", &Circle::y);
        _circle.def_readwrite("radius", &Circle::radius);

        py::class_<Arc> _arc(m, "Arc", _circle);
        _arc.def(py::init<>());
        _arc.def(py::init<double, double, double, double, double>());
        _arc.def_readwrite("start_phi", &Arc::start_phi);
        _arc.def_readwrite("end_phi", &Arc::end_phi);
        _arc.def_readwrite("point_order", &Arc::point_order);

        py::enum_<Arc::PointOrder>(_arc, "PointOrder")
            .value("PointOrderPositive", Arc::PointOrder::PointOrderPositive)
            .value("PointOrderNegative", Arc::PointOrder::PointOrderNegative)
            .export_values();

        /******************************************************
        finding
        ******************************************************/
        py::class_<FindBase> _find_base(m, "FindBase");
        _find_base.def("set_align", &FindBase::set_align);
        _find_base.def("set_edge_param", &FindBase::set_edge_param);
        _find_base.def_readonly("regions", &FindBase::regions);

        py::class_<FindBase::EdgeParam> _edge_param(_find_base, "EdgeParam");
        _edge_param.def(py::init<>());
        _edge_param.def_readwrite("sigma", &FindBase::EdgeParam::sigma);
        _edge_param.def_readwrite("threshold", &FindBase::EdgeParam::threshold);
        _edge_param.def_readwrite("select", &FindBase::EdgeParam::select);
        _edge_param.def_readwrite("transition", &FindBase::EdgeParam::transition);
        _edge_param.def_readwrite("interpolation", &FindBase::EdgeParam::interpolation);

        py::enum_<FindBase::EdgeParam::Select>(_edge_param, "Select")
            .value("SelectAll", FindBase::EdgeParam::Select::SelectAll)
            .value("SelectFirst", FindBase::EdgeParam::Select::SelectFirst)
            .value("SelectLast", FindBase::EdgeParam::Select::SelectLast)
            .export_values();

        py::enum_<FindBase::EdgeParam::Transition>(_edge_param, "Transition")
            .value("TransitionAll", FindBase::EdgeParam::Transition::TransitionAll)
            .value("TransitionPositive", FindBase::EdgeParam::Transition::TransitionPositive)
            .value("TransitionNegative", FindBase::EdgeParam::Transition::TransitionNegative)
            .export_values();

        py::enum_<FindBase::EdgeParam::Interpolation>(_edge_param, "MeasureInterpolation")
            .value("InterpolationNearestNeighbor", FindBase::EdgeParam::Interpolation::InterpolationNearestNeighbor)
            .value("InterpolationBicubic", FindBase::EdgeParam::Interpolation::InterpolationBicubic)
            .value("InterpolationBilinear", FindBase::EdgeParam::Interpolation::InterpolationBilinear)
            .export_values();

        py::class_<FindBase::EdgePoint> (_find_base, "EdgePoint")
            .def_readwrite("x", &FindBase::EdgePoint::x)
            .def_readwrite("y", &FindBase::EdgePoint::y)
            .def_readwrite("amplitude", &FindBase::EdgePoint::amplitude)
            .def_readwrite("used", &FindBase::EdgePoint::used);

        py::class_<FindPoint> _find_point(m, "FindPoint", _find_base);
        _find_point.def(py::init<>());
        _find_point.def("set_shape_param", &FindPoint::set_shape_param);
        _find_point.def("run", &FindPoint::run);

        py::class_<FindLine> _find_line(m, "FindLine", _find_base);
        _find_line.def(py::init<>());
        _find_line.def("set_fit_param", &FindLine::set_fit_param);
        _find_line.def("set_shape_param", &FindLine::set_shape_param);
        _find_line.def("run", &FindLine::run);

        py::class_<FindCircle> _find_circle(m, "FindCircle", _find_base);
        _find_circle.def(py::init<>());
        _find_circle.def("set_fit_param", &FindCircle::set_fit_param);
        _find_circle.def("set_shape_param", &FindCircle::set_shape_param);
        _find_circle.def("run", &FindCircle::run);

        py::class_<FindPoint::Result> (_find_point, "Result")
            .def_readonly("edges", &FindPoint::Result::edges);

        py::class_<FindLine::ShapeParam> (_find_line, "ShapeParam")
            .def(py::init<>())
            .def_readwrite("line", &FindLine::ShapeParam::line)
            .def_readwrite("length1", &FindLine::ShapeParam::length1)
            .def_readwrite("length2", &FindLine::ShapeParam::length2)
            .def_readwrite("num_measures", &FindLine::ShapeParam::num_measures);

        py::class_<FindLine::Result> (_find_line, "Result")
            .def_readonly("find", &FindLine::Result::find)
            .def_readonly("score", &FindLine::Result::score)
            .def_readonly("edges", &FindLine::Result::edges)
            .def_readonly("line", &FindLine::Result::line);

        py::class_<FindCircle::ShapeParam> (_find_circle, "ShapeParam")
            .def(py::init<>())
            .def_readwrite("arc", &FindCircle::ShapeParam::arc)
            .def_readwrite("length1", &FindCircle::ShapeParam::length1)
            .def_readwrite("length2", &FindCircle::ShapeParam::length2)
            .def_readwrite("num_measures", &FindCircle::ShapeParam::num_measures);

        py::class_<FindCircle::Result> (_find_circle, "Result")
            .def_readonly("find", &FindLine::Result::find)
            .def_readonly("score", &FindLine::Result::score)
            .def_readonly("edges", &FindLine::Result::edges)
            .def_readonly("circle", &FindCircle::Result::circle);

        /******************************************************
        fitting
        ******************************************************/
        py::class_<FitParam> (m, "FitParam")
            .def(py::init<>())
            .def(py::init<double, double>())
            .def_readwrite("min_score", &FitParam::min_score)
            .def_readwrite("distance_threshold", &FitParam::distance_threshold)
            .def_readwrite("max_num_iterations", &FitParam::max_num_iterations)
            .def_readwrite("rand_seed", &FitParam::rand_seed);

        py::class_<FitBase> _fit_base(m, "FitBase");
        _fit_base.def("set_fit_param", &FitBase::set_fit_param);

        py::class_<FitLine> _fit_line(m, "FitLine", _fit_base);
        _fit_line.def(py::init<>());
        _fit_line.def("run", &FitLine::run);

        py::class_<FitCircle> _fit_circle(m, "FitCircle", _fit_base);
        _fit_circle.def(py::init<>());
        _fit_circle.def("run", &FitCircle::run);

        py::class_<FitLine::Result> (_fit_line, "Result")
            .def_readonly("score", &FitLine::Result::score)
            .def_readonly("line", &FitLine::Result::line)
            .def_readonly("used_idxs", &FitLine::Result::used_idxs);

        py::class_<FitCircle::Result> (_fit_circle, "Result")
            .def_readonly("score", &FitCircle::Result::score)
            .def_readonly("circle", &FitCircle::Result::circle)
            .def_readonly("used_idxs", &FitCircle::Result::used_idxs);
}
