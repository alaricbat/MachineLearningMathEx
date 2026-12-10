#ifndef MACHINELEARNINGMATHEX_MAT_H
#define MACHINELEARNINGMATHEX_MAT_H

#pragma once

#include <cstddef>
#include <vector>

class Mat {
public:
    size_t rows;
    size_t cols;
    std::vector<float> data;

    // 建構子宣告
    Mat(size_t r, size_t c, float init_val = 0.0f);

    float& operator()(size_t r, size_t c) {
        return data[r * cols + c];
    }

    const float& operator()(size_t r, size_t c) const {
        return data[r * cols + c];
    }

    // 矩陣轉置：(rows, cols) -> (cols, rows)
    Mat transpose() const;

    // 矩陣乘法
    Mat dot(const Mat& other) const;

    // 矩陣加法（支援同維度相加，以及 (M x N) + (1 x N) 的 Bias 廣播）
    Mat operator+(const Mat& other) const;

    // 原地加法（不額外配置記憶體，適合更新權重或原地加上 Bias）
    Mat& operator+=(const Mat& other);
};

#endif //MACHINELEARNINGMATHEX_MAT_H
