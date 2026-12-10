#ifndef MACHINELEARNINGMATHEX_LINEAR_H
#define MACHINELEARNINGMATHEX_LINEAR_H

#include "../../include/mat/Mat.h"

#include <iostream>
#include <vector>

class Linear {
public:

    explicit Linear(const size_t &in_features, const size_t &out_features, const bool &use_bias, const unsigned int &seed);
    Mat forward(const std::vector<float> &input) const;

    void setWeights(const std::vector<float> &weights);
    void setBias(const std::vector<float> &bias);

    size_t inFeatures() const { return in_features_; }
    size_t outFeatures() const { return out_features_; }

private:
    size_t in_features_;
    size_t out_features_;
    bool use_bias_;
    Mat w_;
    Mat b_;
};

#endif //MACHINELEARNINGMATHEX_LINEAR_H