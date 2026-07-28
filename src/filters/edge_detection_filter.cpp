#include "edge_detection_filter.hpp"

EdgeDetectionFilter::EdgeDetectionFilter(float threshold): MatrixFilter(std::vector<float>{ 0.f, -1.f,  0.f, -1.f,  4.f, -1.f, 0.f, -1.f,  0.f }, 3), threshold_(threshold) {}

AppRes EdgeDetectionFilter::Apply(Bmp &bmp) const {
    GrayscaleFilter().Apply(bmp);
    MatrixFilter::Apply(bmp);

    float t = InBorder(threshold_, 0.0f, 1.0f);
    const size_t w = bmp.GetWidth();
    const size_t h = bmp.GetHeight();

    for (size_t y = 0; y < h; y++) {
        for (size_t x = 0; x < w; x++) {
            Bmp::Rgb& p = bmp.GetPixel(x, y);
            const float bin = (p.r > t) ? 1.f : 0.f;
            p.r = p.g = p.b = bin;
        }
    }
    return AppRes::Ok;
}

BaseFilter* CreateEdgeDetectionFilterFromCmdArgs(const Parser::FilterDescr& fd) {
    if (fd.params.size() != 1) {
        return nullptr;
    }
    try {
        return new EdgeDetectionFilter(std::stof(fd.params[0]));
    }
    catch (...) {
        return nullptr;
    }
}
