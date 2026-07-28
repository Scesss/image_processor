#pragma once

#include "filters/matrix_filter.hpp"
#include "parser/parser.hpp"

BaseFilter* CreateSharpeningFilterFromCmdArgs(const Parser::FilterDescr& fd);

class SharpeningFilter : public MatrixFilter {
public:
    SharpeningFilter();
};
