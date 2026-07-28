#pragma once

#include "filters/non_matrix_filter.hpp"
#include "parser/parser.hpp"

BaseFilter* CreateGrayscaleFilterFromCmdArgs(const Parser::FilterDescr& fd);

class GrayscaleFilter : public NonMatrixFilter {
public:
    AppRes Apply(Bmp& bmp) const override final;
};
