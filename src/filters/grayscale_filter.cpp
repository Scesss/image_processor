#include "grayscale_filter.hpp"

AppRes GrayscaleFilter::Apply(Bmp &bmp) const {
    for (size_t y = 0; y < bmp.GetHeight(); y++) {
        for (size_t x = 0; x < bmp.GetWidth(); ++x) {
            Bmp::Rgb& rgb = bmp.GetPixel(x, y);
            float g = 0.299f * rgb.r + 0.587f * rgb.g + 0.114f * rgb.b;
            rgb.r = rgb.g = rgb.b = g;
        }
    }
    return AppRes::Ok;
}

BaseFilter* CreateGrayscaleFilterFromCmdArgs(const Parser::FilterDescr& fd) {
    if (!fd.params.empty()) {
        return nullptr;
    }

    return new GrayscaleFilter();
}
