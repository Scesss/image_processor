#pragma once

#include <cmath>

#include "filters/matrix_filter.hpp"
#include "parser/parser.hpp"

BaseFilter* CreateGaussianBlurFilterFromCmdArgs(const Parser::FilterDescr& fd);

class GaussianBlurFilter : public MatrixFilter {
public:
    GaussianBlurFilter(float sigma) : sigma_(sigma) {}
    AppRes Apply(Bmp& bmp) const override;
private:
    int BuildKernel(std::vector<float>& k) const;
    size_t SizeFromSigma(float s) const;
    std::vector<float> Build(float sigma) const;
    float sigma_;
};

