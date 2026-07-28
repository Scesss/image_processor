#pragma once

#include "filters/matrix_filter.hpp"
#include "filters/grayscale_filter.hpp"
#include "parser/parser.hpp"

BaseFilter* CreateEdgeDetectionFilterFromCmdArgs(const Parser::FilterDescr& fd);

class EdgeDetectionFilter : public MatrixFilter {
public:
    EdgeDetectionFilter(float threshold);
    AppRes Apply(Bmp& bmp) const override;
private:
    float threshold_;
};
