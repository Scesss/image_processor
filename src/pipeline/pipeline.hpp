#pragma once

#include <vector>

#include "filters/base_filter.hpp"
#include "bmp/bmp.hpp"
#include "app_res/app_res.hpp"

class Pipeline {
public:
    Pipeline() = default;
    ~Pipeline();

    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;
    Pipeline(Pipeline&&) = default;
    Pipeline& operator=(Pipeline&&) = default;

    void Add(BaseFilter* f);
    AppRes Apply(Bmp& bmp) const;
    void Reset();

private:
    std::vector<BaseFilter*> filters_;
};