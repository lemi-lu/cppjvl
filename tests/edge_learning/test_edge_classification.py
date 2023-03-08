import cv2
import numpy as np
import time

from libjvl import *


def test_del_classes(data_dir):
    img1 = cv2.imread(str(data_dir / "pads.png"))
    img2 = cv2.imread(str(data_dir / "pen-01.png"))

    images = [img1, img2]
    labels = ["1", "2"]

    model = ELClassifier()
    param = model.Param()
    param.tfms = [
        "fliplr", "flipud", "brightness", "scale", "translate", "rotate"
    ]
    param.aug_multi = 0
    model.set_param(param)

    model.add(img1, "1")
    model.add(img2, "2")
    model.fit()
    print("---------------------")
    model.del_class("2")
    model.del_class("1")
    model.fit()
    print(model.labelset())
    model.add(img2, "2")
    model.fit()
    for r in model.predict(img2):
        print(r.label, r.score)


def _test_train(data_dir):
    img1 = cv2.imread(str(data_dir / "pads.png"))
    img2 = cv2.imread(str(data_dir / "pen-01.png"))
    img3 = cv2.imread(str(data_dir / "test.png"))
    print("0============")
    img1 = img1[:, :, ::-1]
    img2 = img2[:, :, ::-1]
    img3 = img3[:, :, ::-1]

    images = [img1, img2, img3]
    labels = ["1", "2", "3"]
    print("1============")
    model = ELClassifier()
    param = model.Param()
    param.tfms = [
        "fliplr", "flipud", "brightness", "scale", "translate", "rotate"
    ]
    param.aug_multi = 1
    # roi = RotRect(30, 30, 40, 50, 1.4)
    # param.roi = roi
    print("2============")
    model.set_param(param)

    print("3============")
    for i, (img, label) in enumerate(zip(images, labels)):
        model.add(img, label)
    print("4============")
    t1 = time.time()
    model.fit()
    t2 = time.time()
    print(t2 - t1)
    print(model.labelset())
    print("5============")
    t1 = time.time()
    results = model.predict(img1)
    t2 = time.time()
    print(t2 - t1)
    for r in results:
        print(r.label, r.score)
    print("6============")
    model.save("model.yaml")
    model = ELClassifier()
    model.load("model.yaml")
    print("@@@@")
    print(model.labelset())
    print(model.data_info())
    # model.del_class("3")
    # model.fit()
    print(model.labelset())
    results = model.predict(img1)
    for r in results:
        print(r.label, r.score)
