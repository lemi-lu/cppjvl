import cv2
import numpy as np
from libjvl import *

def test_findcircle(data_dir):
    img = cv2.imread(str(data_dir / 'train.png'), 0)

    sm = ShapeMatching()
    tp = sm.TrainParam()
    tp.down_scale = 2.0
    tp.num_levels = 2
    sm.set_train_param(tp)

    mask = np.zeros_like(img)
    mask[107:380, 119:407] = 1

    sm.train(img, mask)

    #sm.save("template.yaml")
    #sm.load("template.yaml")

    rp = sm.RunParam()
    rp.min_score = 0.7

    sm.set_run_param(rp)

    test_img = cv2.imread(str(data_dir / 'test.png'), 0)
    results = sm.run(test_img)
    #for f in results[0].features:
    #    cv2.circle(test_img, (int(f.x), int(f.y)), 3, (255, 0, 0), 1)
    #cv2.imwrite("debug_img.png", test_img)

    assert len(results) == 1
    assert np.isclose(results[0].x, 264, atol=2.0)
    assert np.isclose(results[0].y, 240, atol=2.0)
    assert np.isclose(results[0].angle, np.deg2rad(-20), atol=np.deg2rad(1.0))
    assert np.isclose(results[0].scale, 1.0)
