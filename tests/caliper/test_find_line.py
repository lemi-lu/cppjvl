import cv2
import numpy as np
from libjvl import *

def test_findline(data_dir):
    img = cv2.imread(str(data_dir / 'pen-01.png'), 0)
    fl = FindLine()

    ep = FindLine.EdgeParam()
    ep.sigma = 1.0
    ep.threshold = 30.0
    ep.transition = ep.TransitionNegative
    fl.set_edge_param(ep)

    fp = FitParam()
    fp.min_score = 0.5
    fl.set_fit_param(fp)

    sp = FindLine.ShapeParam()
    sp.length1 = 40
    sp.length2 = 5
    sp.num_measures = 6
    y_begin = [208,137,213,90]
    x_begin = [49,327,139,307]
    y_end = [100,201,214,89]
    x_end = [82,318,56,375]
    find_x_begin = []
    find_y_begin = []
    find_x_end = []
    find_y_end = []
    for yb, xb, ye, xe in zip(y_begin, x_begin, y_end, x_end):
        sp.line.x_begin = xb
        sp.line.y_begin = yb
        sp.line.x_end = xe
        sp.line.y_end = ye
        fl.set_shape_param(sp)
        result = fl.run(img)
        find_x_begin.append(result.line.x_begin)
        find_y_begin.append(result.line.y_begin)
        find_x_end.append(result.line.x_end)
        find_y_end.append(result.line.y_end)

    y_begin_t = [208,137,214,89.5]
    x_begin_t = [49,327,139,307]
    y_end_t = [100,201,214,89]
    x_end_t = [82,318,56,375]
    assert np.isclose(find_x_begin, x_begin_t, atol=0.5).all()
    assert np.isclose(find_y_begin, y_begin_t, atol=0.5).all()
    assert np.isclose(find_x_end, x_end_t, atol=0.5).all()
    assert np.isclose(find_y_end, y_end_t, atol=0.5).all()

