#include "../../include/mat/Mat.h"

#include <stdexcept>

Mat::Mat(size_t r, size_t c, float init_val)
        : rows(r), cols(c), data(r * c, init_val) {}

Mat Mat::dot(const Mat& other) const {
    if (cols != other.rows) {
        throw std::invalid_argument("Matrix dimensions do not match for dot product.");
    }

    Mat result(rows, other.cols, 0.0f);

    for (size_t i = 0; i < rows; ++i) {
        for (size_t k = 0; k < cols; ++k) {
            float a_ik = (*this)(i, k);
            for (size_t j = 0; j < other.cols; ++j) {
                result(i, j) += a_ik * other(k, j);
            }
        }
    }
    return result;
}

Mat Mat::transpose() const {
    Mat result(cols, rows, 0.0f);

    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            result(c, r) = (*this)(r, c);
        }
    }

    return result;
}

Mat Mat::operator+(const Mat& other) const {
    // 情況 1：完全相同維度 (M x N) + (M x N)
    if (rows == other.rows && cols == other.cols) {
        Mat result(rows, cols, 0.0f);
        // 一維陣列直接線性相加，效能極佳
        for (size_t i = 0; i < data.size(); ++i) {
            result.data[i] = data[i] + other.data[i];
        }
        return result;
    }

    // 情況 2：Bias 廣播加法 (M x N) + (1 x N)
    if (cols == other.cols && other.rows == 1) {
        Mat result(rows, cols, 0.0f);
        for (size_t i = 0; i < rows; ++i) {
            for (size_t j = 0; j < cols; ++j) {
                result(i, j) = (*this)(i, j) + other(0, j);
            }
        }
        return result;
    }

    throw std::invalid_argument("Matrix dimensions do not match for addition.");
}

Mat& Mat::operator+=(const Mat& other) {
    // 情況 1：完全相同維度
    if (rows == other.rows && cols == other.cols) {
        for (size_t i = 0; i < data.size(); ++i) {
            data[i] += other.data[i];
        }
        return *this;
    }

    // 情況 2：Bias 原地廣播加法
    if (cols == other.cols && other.rows == 1) {
        for (size_t i = 0; i < rows; ++i) {
            for (size_t j = 0; j < cols; ++j) {
                (*this)(i, j) += other(0, j);
            }
        }
        return *this;
    }

    throw std::invalid_argument("Matrix dimensions do not match for in-place addition.");
}