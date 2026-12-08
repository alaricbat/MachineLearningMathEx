#ifndef MACHINELEARNINGMATHEX_TOKENTYPEEMBEDDING_H
#define MACHINELEARNINGMATHEX_TOKENTYPEEMBEDDING_H

#include <iostream>
#include <vector>
#include <random>

class TokenTypeEmbedding {

public:
    explicit TokenTypeEmbedding(size_t num_types = 2, size_t dim = 384, unsigned int seed = 42);
    std::vector<float> forward(const std::vector<int> &token_type_ids) const;

private:
    size_t num_types_;
    size_t dim_;
    std::vector<float> table_;
};

#endif //MACHINELEARNINGMATHEX_TOKENTYPEEMBEDDING_H