#include "my_filter.hpp"

MyFilter::MyFilter(size_t len_line): MatrixFilter({0.f, 0.f,  0.f, 0.f, 0.f,  0.f, 0.f, 0.f,  0.f, 0.f,  2.5f, -2.5f, 1.f, -2.5f,  2.5f,  2.5f, 0.f,  2.5f, 2.5f, 0.f,  -5.f, 2.5f, 0.f,  -5.f, 0.f}, 5), len_line_(len_line) {}

BaseFilter* CreateMyFilterFilterFromCmdArgs(const Parser::FilterDescr& fd) {
    if (fd.params.size() != 1) {
        return nullptr;
    }
    try {
        int x = std::stoi(fd.params[0]);
        if (x <= 0) {
            return nullptr;
        }
        return new MyFilter(x);
    }
    catch (...) {
        return nullptr;
    }
}

AppRes MyFilter::Apply(Bmp& bmp) const {
    MatrixFilter::Apply(bmp);
    for (size_t y = 0; y < bmp.GetHeight(); y++) {
        for (size_t x = 0; x < bmp.GetWidth(); x++) {
            if (((x + y) % (2 * len_line_)) < len_line_) {
                Bmp::Rgb &rgb = bmp.GetPixel(x, y);
                rgb.r = 1.0f - rgb.r;
                rgb.g = 1.0f - rgb.g;
                rgb.b = 1.0f - rgb.b;
            }
        }
    }
}
