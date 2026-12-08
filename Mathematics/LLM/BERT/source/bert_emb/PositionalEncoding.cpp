#include "../../include/bert_emb/PositionalEncoding.h"

#include <cmath>

PositionalEncoding::PositionalEncoding(const unsigned int &padding, const unsigned int &dim)
: padding_(padding), dim_(dim){}

std::vector<float> PositionalEncoding::build() const {

    std::vector<float> result(padding_ * dim_, 0.0);
    const auto d_model = static_cast<double>(dim_);

    for (unsigned int i = 0; i < padding_; ++i) {
        unsigned int start_idx = i * dim_;
        const auto pos = static_cast<double>(i);
        for (unsigned int j = 0; j < dim_; ++j) {
            const unsigned int pair_idx = j / 2;
            const double denom = pow(1000.0, static_cast<double>(pair_idx) / d_model);
            const auto angle = pos / denom;
            result[start_idx + j] = static_cast<float>((j % 2 == 0) ? sin(angle) : cos(angle));
        }
    }

    return result;
}

