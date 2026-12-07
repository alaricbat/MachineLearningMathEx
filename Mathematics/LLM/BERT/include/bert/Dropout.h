#ifndef MACHINELEARNINGMATHEX_DROPOUT_H
#define MACHINELEARNINGMATHEX_DROPOUT_H

#pragma once
#include <iostream>
#include <random>
#include <vector>

class Dropout {

public:
    explicit Dropout(float drop_prob = 0.1f, unsigned int seed = 42);
    std::vector<float> forward(const std::vector<float> &input, bool training = true);
private:
    float drop_prob_;
    std::mt19937 rng_;

};

#endif //MACHINELEARNINGMATHEX_DROPOUT_H