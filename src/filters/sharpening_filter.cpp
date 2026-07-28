#include "sharpening_filter.hpp"

SharpeningFilter::SharpeningFilter() : MatrixFilter({0.f, -1.f,  0.f, -1.f,  5.f, -1.f, 0.f, -1.f,  0.f}, 3) {}

BaseFilter* CreateSharpeningFilterFromCmdArgs(const Parser::FilterDescr& fd) {
    if (!fd.params.empty()) {
        return nullptr;
    }
    return new SharpeningFilter();
}
