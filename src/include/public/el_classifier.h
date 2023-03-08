//
// Created by 14902 on 2023/3/6.
//

#pragma once
#ifndef JVL_EL_CLASSIFIER_H
#define JVL_EL_CLASSIFIER_H

#include "opencv2/opencv.hpp"
#include "geometry.h"

namespace jvl {

    class ELClassifier {

    public:
        struct Param {
            RotRect roi;
            std::vector<std::string> tfms;
            int aug_multi = 0;
            std::vector<float> img_mean = {0.485, 0.456, 0.406};
            std::vector<float> img_std = {0.229, 0.224, 0.225};
            std::vector<int> inp_size = {224, 224};
        };

        struct Result {
            std::string label;
            double score;
        };

    private:
        ELClassifier::Param param;

    private:
        void *model{};

    public:
        ELClassifier();

        ~ELClassifier();

        void set_param(const ELClassifier::Param &param_);

        ELClassifier::Param get_param() const;

        void add(const cv::Mat &image, const std::string &label);

        void fit();

        std::vector<std::string> labelset();

        std::vector<ELClassifier::Result> predict(const cv::Mat &image);

        std::map<std::string, int> data_info();

        void del_class(const std::string& label);

        void save(const std::string& path);

        void load(const std::string& path);

    };

}

#endif //JVL_EL_CLASSIFIER_H
