#include "matrix_filter.hpp"

#include <stdexcept>

AppRes MatrixFilter::Apply(Bmp &bmp) const {
    const int width = bmp.GetWidth();
    const int height = bmp.GetHeight();
    const int d = size_ / 2;

    Bmp out(bmp.GetWidth(), bmp.GetHeight());

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float res_r = 0.f, res_g = 0.f, res_b = 0.f;
            size_t k = 0;
            for (int dy = -d; dy <= d; dy++) {
                for (int dx = -d; dx <= d; dx++, k++) {
                    const float w = kernel_[k];
                    res_r += w * PixelInBorderColor(bmp, x + dx, y + dy, 'r');
                    res_g += w * PixelInBorderColor(bmp, x + dx, y + dy, 'g');
                    res_b += w * PixelInBorderColor(bmp, x + dx, y + dy, 'b');
                }
            }
            Bmp::Rgb& q = out.GetPixel(static_cast<size_t>(x), static_cast<size_t>(y));
            q.r = InBorder(res_r, 0.f, 1.f);
            q.g = InBorder(res_g, 0.f, 1.f);
            q.b = InBorder(res_b, 0.f, 1.f);
        }
    }
    bmp.Swap(out);
    return AppRes::Ok;
}

MatrixFilter::MatrixFilter(const std::vector<float> &kernel, size_t size):
    kernel_(kernel), size_(size) {
    if (size_ == 0 || (size_ % 2) == 0) {
        throw std::invalid_argument("MatrixFilter: size must be odd and > 0");
    }
    if (kernel_.size() != size_ * size_) {
        throw std::invalid_argument("MatrixFilter: kernel size mismatch");
    }
}

int MatrixFilter::InBorder(int x, int l, int r) const {
    if (x <= l) {
        return l;
    } else if (x >= r) {
        return r;
    } else {
        return x;
    }
}

float MatrixFilter::InBorder(float x, float l, float r) const {
    if (x <= l) {
        return l;
    } else if (x >= r) {
        return r;
    } else {
        return x;
    }
}

float MatrixFilter::PixelInBorderColor(const Bmp &bmp, int x, int y, char color) const {
    const size_t rx = static_cast<size_t>(InBorder(x, 0, static_cast<int>(bmp.GetWidth()) - 1));
    const size_t ry = static_cast<size_t>(InBorder(y, 0, static_cast<int>(bmp.GetHeight()) - 1));
    const Bmp::Rgb& p = bmp.GetPixel(rx, ry);
    switch (color) {
        case 'r':
            return p.r;
        case 'g':
            return p.g;
        case 'b':
            return p.b;
        default:
            return p.r;
    }
}
