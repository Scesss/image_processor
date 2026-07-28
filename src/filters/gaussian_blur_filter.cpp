#include "gaussian_blur_filter.hpp"

int GaussianBlurFilter::BuildKernel(std::vector<float>& k) const {
    if (sigma_ <= 0.0f) {
        k.clear();
        return 0;
    }

    int r = static_cast<int>(std::ceil(3.0f * sigma_));

    if (r <= 0) {
        k.clear();
        return 0;
    }

    const int size = 2 * r + 1;
    k.resize(size);
    const float sigma2 = 2.0f * sigma_ * sigma_;

    float sum = 0.0f;

    for (int i = -r; i <= r; ++i) {
        float w = std::exp(-(i * i) / sigma2);
        k[i + r] = w;
        sum += w;
    }

    if (sum > 0.f) {
        const float inv = 1.0f / sum;
        for (float& v : k) {
            v *= inv;
        }
    }

    return r;
}

AppRes GaussianBlurFilter::Apply(Bmp& bmp) const {
    const int width  = static_cast<int>(bmp.GetWidth());
    const int height = static_cast<int>(bmp.GetHeight());

    if (width <= 0 || height <= 0) {
        return AppRes::Ok;
    }

    std::vector<float> kern;
    const int r = BuildKernel(kern);
    if (r <= 0) {
        return AppRes::Ok;
    }

    Bmp out(bmp.GetWidth(), bmp.GetHeight());

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float res_r = 0.f;
            float res_g = 0.f;
            float res_b = 0.f;
            for (int dx = -r; dx <= r; ++dx) {
                int sx = InBorder(x + dx, 0, width - 1);

                const float w = kern[dx + r];
                const Bmp::Rgb& p = bmp.GetPixel(static_cast<std::size_t>(sx), static_cast<std::size_t>(y));
                res_r += w * p.r;
                res_g += w * p.g;
                res_b += w * p.b;
            }
            Bmp::Rgb& q = out.GetPixel(static_cast<size_t>(x), static_cast<size_t>(y));
            q.r = res_r; q.g = res_g; q.b = res_b;
        }
    }

    bmp.Swap(out);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float res_r = 0.0f;
            float res_g = 0.0f;
            float res_b = 0.0f;
            for (int dy = -r; dy <= r; ++dy) {
                int sy = y + dy;
                sy = InBorder(sy, 0, height - 1);
                const float w = kern[dy + r];
                const Bmp::Rgb& p = bmp.GetPixel(static_cast<size_t>(x), static_cast<size_t>(sy));
                res_r += w * p.r;
                res_g += w * p.g;
                res_b += w * p.b;
            }
            Bmp::Rgb& q = out.GetPixel(static_cast<std::size_t>(x), static_cast<std::size_t>(y));
            q.r = InBorder(res_r, 0.0f, 1.0f);
            q.g = InBorder(res_g, 0.0f, 1.0f);
            q.b = InBorder(res_b, 0.0f, 1.0f);
        }
    }

    bmp.Swap(out);
    return AppRes::Ok;
}

BaseFilter* CreateGaussianBlurFilterFromCmdArgs(const Parser::FilterDescr& fd) {
    if (fd.params.size() != 1) {
        return nullptr;
    }

    try {
        return new GaussianBlurFilter(stof(fd.params[0]));
    }
    catch (...) {
        return nullptr;
    }
}
