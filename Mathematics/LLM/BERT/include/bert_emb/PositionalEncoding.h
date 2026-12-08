#ifndef MACHINELEARNINGMATHEX_POSITIONALENCODING_H
#define MACHINELEARNINGMATHEX_POSITIONALENCODING_H

#include <iostream>
#include <vector>

class PositionalEncoding {

public:
    explicit PositionalEncoding(const unsigned int &padding = 128, const unsigned int &dim = 384);
    std::vector<float> build() const;

private:
    unsigned int dim_;
    unsigned int padding_;
};

#endif //MACHINELEARNINGMATHEX_POSITIONALENCODING_H
