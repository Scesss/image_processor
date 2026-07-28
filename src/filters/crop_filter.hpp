#pragma once

#include "filters/non_matrix_filter.hpp"
#include "parser/parser.hpp"

BaseFilter* CreateCropFilterFromCmdArgs(const Parser::FilterDescr& fd);

class CropFilter : public NonMatrixFilter {
public:
    CropFilter(size_t width, size_t height);
    AppRes Apply(Bmp& bmp) const override final;
private:
    size_t width_;
    size_t height_;
};
