#ifndef MACHINELEARNINGMATHEX_EMBEDDINGTABLE_H
#define MACHINELEARNINGMATHEX_EMBEDDINGTABLE_H

#include <iostream>
#include <vector>
#include <unordered_map>
#include "ByteLevelBPE.h"

class EmbeddingTable {
public:
    static std::vector<int> encode(
            const std::string &text,
            const std::unordered_map<std::string, int> &token_ids,
            const std::unordered_map<std::pair<std::string, std::string>, int, PairHash> &merge_rank);

    static std::vector<int> padding(
            const std::vector<int> &encode_lst);
private:
    static const int MAX_PADDING = 128;
};

#endif //MACHINELEARNINGMATHEX_EMBEDDINGTABLE_H
