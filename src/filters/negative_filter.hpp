#pragma once

#include "filters/non_matrix_filter.hpp"
#include "parser/parser.hpp"

BaseFilter* CreateNegativeFilterFromCmdArgs(const Parser::FilterDescr& fd);

class NegativeFilter : public NonMatrixFilter {
public:
    AppRes Apply(Bmp& bmp) const override final;
};
