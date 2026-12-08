#include "../../include/bert_emb/Dropout.h"

Dropout::Dropout(float drop_prob, unsigned int seed)
: drop_prob_(drop_prob), rng_(seed){
    if (drop_prob < 0.0f || drop_prob >= 1) {
        throw std::invalid_argument("drop_prob must be in [0.0, 1.0)");
    }
}

std::vector<float> Dropout::forward(const std::vector<float> &input, bool training) {

    if (!training || drop_prob_ == 0.0f) {
        return input;
    }

    std::vector<float> output(input.size(), 0.0);
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);

    const float scale = 1.0f / (1.0f - drop_prob_);

    for (int i = 0; i < input.size(); ++i) {
        if (dist(rng_) >= drop_prob_) {
            output[i] = input[i] * scale;
        }
    }

    return output;
}