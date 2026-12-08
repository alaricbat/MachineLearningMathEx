#include "../../include/bert_emb/BertEmbedding.h"

BertEmbedding::BertEmbedding(const size_t max_vocab, const size_t max_len, const size_t max_hidden,
                             const size_t num_types, const float dropout_prob, const size_t seed):
                             max_len_(128),
                             max_hidden_(384),
                             token_emb_(max_vocab, max_hidden, 0, seed),
                             pos_enc_(max_len, max_hidden),
                             type_emb_(num_types, max_hidden, seed),
                             layer_norm_(max_hidden, 0.5, 0.5, 1e-5),
                             dropout_(0.1f, seed){

}

std::vector<float>
BertEmbedding::forward(
        const std::vector<int> &aligned_ids,
        const std::vector<int> &token_type_ids,
        bool training) {

    const size_t total = max_hidden_ * max_len_;
    std::vector<float> tok = token_emb_.lookup(aligned_ids);
    std::cout << "[tok]:" << tok.size() << std::endl;
    std::vector<float> pos = pos_enc_.build();
    std::cout << "[pos]:" << pos.size() << std::endl;
    std::vector<float> typ = type_emb_.forward(token_type_ids);
    std::cout << "[typ]:" << typ.size() << std::endl;

    std::vector<float> sum(total, 0.0f);
    for (size_t i = 0; i < total; ++i) {
        sum[i] = tok[i] + pos[i] + typ[i];
    }

    std::vector<float> normed = layer_norm_.forward(sum, aligned_ids.size());
    return sum;

}