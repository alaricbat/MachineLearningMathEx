#include "../../include/bert_emb/TokenTypeEmbedding.h"


TokenTypeEmbedding::TokenTypeEmbedding(size_t num_types, size_t dim, unsigned int seed)
: num_types_(num_types), dim_(dim), table_(num_types * dim, 0.0f){
    std::mt19937 gen(seed);
    std::normal_distribution<float> dist(0.0, 0.02);
    for (float &w : table_) {
        w = dist(gen);
    }
}

std::vector<float> TokenTypeEmbedding::forward(const std::vector<int> &token_type_ids) const {
    std::vector<float> output(token_type_ids.size() * dim_, 0.0f);
    for (size_t t = 0; t < token_type_ids.size(); ++t) {
        int type_id = token_type_ids[t];
        if (type_id < 0 || static_cast<size_t>(type_id) >= num_types_) {
            type_id = 0;
        }
        const size_t src = static_cast<size_t>(type_id) * dim_;
        const size_t dst = t * dim_;
        for (size_t d = 0; d < dim_; ++d) {
            output[dst + d] = table_[src + d];
        }
    }
    return output; // 128 * 384 = 49,152 floats
}