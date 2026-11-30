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
            const std::unordered_map<std::pair<std::string, std::string>, int, PairHash> &merge_rank
            );
};

#endif //MACHINELEARNINGMATHEX_EMBEDDINGTABLE_H
