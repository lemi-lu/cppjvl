import cv2
import numpy as np
from libjvl import *


def test_findline(data_dir):
    img = cv2.imread(str(data_dir / 'pen-01.png'), 0)
    fp = FindPoint()

    ep = FindPoint.EdgeParam()
    ep.sigma = 1.0
    ep.threshold = 30.0
    ep.transition = ep.TransitionNegative
    fp.set_edge_param(ep)

    region = RotRect(70, 145, 50, 32, np.deg2rad(-5))
    fp.set_shape_param(region)
    result = fp.run(img)
    assert len(result.edges) == 1

    edge = result.edges[0]
    assert np.isclose([edge.x, edge.y, edge.amplitude],
            [68, 145, -31], atol=0.5).all()
