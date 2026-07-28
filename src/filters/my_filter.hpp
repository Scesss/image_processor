#pragma once

#include "filters/matrix_filter.hpp"
#include "parser/parser.hpp"

BaseFilter* CreateMyFilterFilterFromCmdArgs(const Parser::FilterDescr& fd);

class MyFilter : public MatrixFilter {
public:
    MyFilter(size_t len_line);
    AppRes Apply(Bmp& bmp) const override final;
private:
    size_t len_line_;
};
