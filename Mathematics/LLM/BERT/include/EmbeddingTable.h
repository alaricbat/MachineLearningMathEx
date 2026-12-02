#ifndef MACHINELEARNINGMATHEX_EMBEDDINGTABLE_H
#define MACHINELEARNINGMATHEX_EMBEDDINGTABLE_H

#include <iostream>
#include <vector>
#include <unordered_map>
#include "ByteLevelBPE.h"

class EmbeddingTable {
public:

    explicit EmbeddingTable(
            size_t vocab_size = 10246,
            size_t emded_dim = 384,
            int pad_id = 0,
            unsigned int seed = 42);

    std::vector<int> encode(
            const std::string &text,
            const std::unordered_map<std::string, int> &token_ids,
            const std::unordered_map<std::pair<std::string, std::string>, int, PairHash> &merge_rank);

    std::vector<int> padding(
            const std::vector<int> &encode_lst) const;

    std::vector<int> paddingWithMask(
            const std::vector<int> &encode_lst,
            std::vector<int> &attention_mask) const;

    std::vector<float> lookup(
            const std::vector<int> &token_ids
            ) const;

    size_t vocabSize() const { return vocab_size_; }
    size_t embedDim() const { return embed_dim_; }

private:
    static constexpr int MAX_PADDING = 128;
    size_t vocab_size_;
    size_t embed_dim_;
    int pad_id_;
    std::vector<float> weights_; // 大小 = vocab_size_ * embed_dim_
};

#endif //MACHINELEARNINGMATHEX_EMBEDDINGTABLE_H
