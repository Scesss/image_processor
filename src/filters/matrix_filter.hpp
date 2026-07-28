#pragma once

#include "filters/base_filter.hpp"

class MatrixFilter : public BaseFilter {
public:
    AppRes Apply(Bmp& bmp) const override;
protected:
    MatrixFilter(const std::vector<float>& kernel, size_t size);
    MatrixFilter() = default;
    float InBorder(float x, float l, float r) const;
    int InBorder(int x, int l, int r) const;
    float PixelInBorderColor(const Bmp& bmp, int x, int y, char color) const;
private:
    std::vector<float> kernel_;
    std::size_t size_;
};