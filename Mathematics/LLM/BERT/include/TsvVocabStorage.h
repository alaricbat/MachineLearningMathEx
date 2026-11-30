#ifndef MACHINELEARNINGMATHEX_TSVVOCABSTORAGE_H
#define MACHINELEARNINGMATHEX_TSVVOCABSTORAGE_H

#include "interface/IVocabStorage.h"
#include "ByteLevelBPE.h"

class TsvVocabStorage : IVocabStorage {
public:
    bool save(const std::unordered_map<std::string, int>& token_ids,
                   const std::string& filepath) const override;
    bool saveMergeRank(
            const std::unordered_map<std::pair<std::string, std::string>,
                    int,
                    PairHash>& merge_rank,
            const std::string& filepath) const override;
    bool load(std::unordered_map<std::string, int>& token_ids,
                      const std::string& filepath) const override;
    bool loadMergeRank(
            std::unordered_map<std::pair<std::string, std::string>, int, PairHash>& merge_rank,
            const std::string& filepath) const override;
    ~TsvVocabStorage() override = default;
private:
    static std::string escape(const std::string& s);
    static std::string unescape(const std::string& s);
};

#endif //MACHINELEARNINGMATHEX_TSVVOCABSTORAGE_H
