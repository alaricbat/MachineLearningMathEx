#include "../../include/bert_layer/Linear.h"

#include <random>

Linear::Linear(const size_t &in_features, const size_t &out_features, const bool &use_bias, const unsigned int &seed):
in_features_(in_features),
out_features_(out_features),
use_bias_(use_bias),
w_(out_features, in_features, 0.0f),
b_(1, use_bias ? out_features : 0, 0.0f) {

    if (in_features_ == 0 || out_features_ == 0) {
        throw std::invalid_argument("Linear in_features and out_features must be > 0.");
    }

    std::mt19937 gen(seed);
    float stddev = std::sqrt(1.0f /static_cast<float>(in_features_));
    std::normal_distribution<float> dist(0, stddev);

    for (float &w : w_.data) {
        w = dist(gen);
    }

    if (use_bias_) {
        for (float &b : b_.data) {
            b = dist(gen);
        }
    }

}

void Linear::setWeights(const std::vector<float> &weights) {
    if (weights.size() != in_features_ * out_features_) {
        throw std::invalid_argument("Linear weights size does not match [out_features, in_features].");
    }
    w_.data = weights;
}

void Linear::setBias(const std::vector<float> &bias) {
    if (!use_bias_) {
        throw std::invalid_argument("Linear bias is disabled (use_bias = false).");
    }
    if (bias.size() != out_features_) {
        throw std::invalid_argument("Linear bias size does not match out_features.");
    }
    b_.data = bias;
}

Mat Linear::forward(const std::vector<float> &input) const {

    unsigned long rows = input.size() / in_features_;

    Mat x(rows, in_features_, 0.0f);
    x.data = input;
    Mat w_transpose = w_.transpose();
    Mat output = x.dot(w_transpose);
    if (use_bias_) {
        output = output + b_;
    }

    return output;
}