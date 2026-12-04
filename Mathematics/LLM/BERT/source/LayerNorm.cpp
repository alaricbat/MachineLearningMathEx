#include "../include/LayerNorm.h"

LayerNorm::LayerNorm(size_t dim, float gamma, float beta, float eps)
: dim_(dim), gamma_(gamma), beta_(beta), eps_(eps){}

std::vector<float> LayerNorm::forward(const std::vector<float> &input, const unsigned int &padding_size) {

    std::vector<float> mu(padding_size, 0.0);
    std::vector<float> var(padding_size, 0.0);

    for (unsigned int i = 0; i < padding_size; ++i) {
        unsigned int start_idx = i * padding_size;
        unsigned int end_idx = start_idx + dim_;
        std::vector<float> input_i(input.begin() + start_idx, input.begin() + end_idx);
        float avg_i = 0.0;
        for (const auto &entry : input_i) {
            avg_i += entry;
        }
        mu[i] = avg_i / static_cast<float>(dim_);
    }

    for (unsigned int i = 0; i < padding_size; ++i) {
        unsigned int start_idx = i * padding_size;
        unsigned int end_idx = start_idx + dim_;
        std::vector<float> input_i(input.begin() + start_idx, input.begin() + end_idx);
        std::vector<float> var_i(dim_, 0.0);
        for (unsigned int j = 0; j < dim_; ++j) {
            var_i[j] = input_i[j] - mu[i];
        }
        float sum_var = 0.0;
        for (const auto &entry : var_i) {
            sum_var += entry;
        }
        var[i] = sum_var / static_cast<float >(dim_);
    }

    for (const auto &entry : var) {
        std::cout << entry << std::endl;
    }

    return mu;

}