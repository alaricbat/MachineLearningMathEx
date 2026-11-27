#ifndef MACHINELEARNINGMATHEX_IVOCABSTORAGE_H
#define MACHINELEARNINGMATHEX_IVOCABSTORAGE_H

#include <unordered_map>
#include <string>

class IVocabStorage {
public:
    virtual ~IVocabStorage() = default;
    virtual bool save(const std::unordered_map<std::string, int>& token_ids,
                      const std::string& filepath) const = 0;
    virtual bool load(std::unordered_map<std::string, int>& token_ids,
                      const std::string& filepath) const = 0;
};

#endif //MACHINELEARNINGMATHEX_IVOCABSTORAGE_H
