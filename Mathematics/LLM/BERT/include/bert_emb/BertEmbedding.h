#ifndef MACHINELEARNINGMATHEX_BERTEMBEDDING_H
#define MACHINELEARNINGMATHEX_BERTEMBEDDING_H

#include "Dropout.h"
#include "LayerNorm.h"
#include "EmbeddingTable.h"
#include "PositionalEncoding.h"
#include "TokenTypeEmbedding.h"

class BertEmbedding {
public:
    explicit BertEmbedding(
            size_t max_vocab = 10246,
            size_t max_len = 128,
            size_t max_hidden = 384,
            size_t num_types = 2,
            float dropout_prob = 0.1f,
            size_t seed = 42
            );
    std::vector<float> forward(
            const std::vector<int> &aligned_ids,
            const std::vector<int> &token_type_ids,
            bool training
            );

private:
    size_t max_len_;
    size_t max_hidden_;
    EmbeddingTable token_emb_;
    PositionalEncoding pos_enc_;
    TokenTypeEmbedding type_emb_;
    LayerNorm layer_norm_;
    Dropout dropout_;
};

#endif //MACHINELEARNINGMATHEX_BERTEMBEDDING_H
