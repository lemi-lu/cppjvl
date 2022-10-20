import cv2
import numpy as np
from libjvl import *

def test_findcircle(data_dir):
    img = cv2.imread(str(data_dir / 'pads.png'), 0)
    fc = FindCircle()

    ep = FindCircle.EdgeParam()
    ep.sigma = 1.5
    ep.threshold = 2.0
    ep.transition = ep.TransitionPositive
    fc.set_edge_param(ep)

    fp = FitParam()
    fp.min_score = 0.9
    fc.set_fit_param(fp)

    sp = FindCircle.ShapeParam()
    sp.length1 = 12
    sp.length2 = 5
    sp.num_measures = 15
    sp.arc.start_phi = 0
    sp.arc.end_phi = np.deg2rad(360)
    sp.arc.point_order = Arc.PointOrderPositive

    init_y = [52, 141, 230, 319, 408, 497, 52, 141, 230, 319, 408, 497]
    init_x = [348, 348, 348, 348, 348, 348, 438, 438, 438, 438, 438, 438]
    find_x = []
    find_y = []
    find_radius = []
    for x, y in zip(init_x, init_y):
        sp.arc.x = x
        sp.arc.y = y
        sp.arc.radius = 23
        fc.set_shape_param(sp)
        result = fc.run(img)
        find_x.append(result.circle.x)
        find_y.append(result.circle.y)
        find_radius.append(result.circle.radius)

    x_t = [347.999, 348.405, 348.869, 349.031, 349.088, 349.128, 436.167, 437.103, 437.447, 437.635, 437.797, 437.727]
    y_t = [51.1348, 139.679, 228.812, 317.893, 407.216, 495.626, 51.4823, 139.711, 228.417, 317.617, 406.505, 495.902]
    radius_t = [27.5342, 27.221, 27.4063, 27.476, 27.3719, 27.2875, 27.0474, 27.31, 27.3824, 27.3658, 27.3562, 27.1376]
    assert np.isclose(find_x, x_t, atol=1.00).all()
    assert np.isclose(find_y, y_t, atol=1.00).all()
    assert np.isclose(find_radius, radius_t, atol=1.00).all()
