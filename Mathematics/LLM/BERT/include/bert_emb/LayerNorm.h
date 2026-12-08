#ifndef MACHINELEARNINGMATHEX_LAYERNORM_H
#define MACHINELEARNINGMATHEX_LAYERNORM_H

#include <iostream>
#include <cstddef>
#include <vector>

class LayerNorm {

public:
    explicit LayerNorm(size_t dim, float gamma, float beta, float eps);
    std::vector<float> forward(const std::vector<float> &input, const unsigned int &padding_size);

private:
    float eps_;
    size_t dim_;
    float gamma_;
    float beta_;

};

#endif //MACHINELEARNINGMATHEX_LAYERNORM_H
