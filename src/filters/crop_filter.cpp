#include "crop_filter.hpp"

AppRes CropFilter::Apply(Bmp &bmp) const {
    size_t new_height = std::min(height_, bmp.GetHeight());
    size_t new_width = std::min(width_, bmp.GetWidth());
    bmp.Resize(new_width, new_height);
    return AppRes::Ok;
}

CropFilter::CropFilter(size_t width, size_t height): width_(width), height_(height) {}

BaseFilter* CreateCropFilterFromCmdArgs(const Parser::FilterDescr& fd) {
    if (fd.params.size() != 2) {
        return nullptr;
    }
    try {
        return new CropFilter(std::stoi(fd.params[0]), std::stoi(fd.params[1]));
    }
    catch (...) {
        return nullptr;
    }
}
