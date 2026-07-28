#include "negative_filter.hpp"

AppRes NegativeFilter::Apply(Bmp &bmp) const {
    for (size_t y = 0; y < bmp.GetHeight(); y++) {
        for (size_t x = 0; x < bmp.GetWidth(); ++x) {
            Bmp::Rgb& rgb = bmp.GetPixel(x, y);
            rgb.r = 1.0f - rgb.r;
            rgb.g = 1.0f - rgb.g;
            rgb.b = 1.0f - rgb.b;
        }
    }
    return AppRes::Ok;
}

BaseFilter* CreateNegativeFilterFromCmdArgs(const Parser::FilterDescr& fd) {
    if (!fd.params.empty()) {
        return nullptr;
    }
    return new NegativeFilter();
}
