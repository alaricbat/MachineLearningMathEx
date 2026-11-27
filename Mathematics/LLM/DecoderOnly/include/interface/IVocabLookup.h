#ifndef MACHINELEARNINGMATHEX_IVOCABLOOKUP_H
#define MACHINELEARNINGMATHEX_IVOCABLOOKUP_H

#include <cstddef>
#include <string>

class IVocabLookup {
public:
    virtual ~IVocabLookup() = default;
    [[nodiscard]]
    virtual size_t size() const = 0;
    [[nodiscard]]
    virtual int get_id(const std::string& token) const = 0;
    [[nodiscard]]
    virtual std::string get_token(int id) const = 0;
};

#endif //MACHINELEARNINGMATHEX_IVOCABLOOKUP_H
