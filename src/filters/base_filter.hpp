#pragma once

#include "bmp/bmp.hpp"
#include "app_res/app_res.hpp"

class BaseFilter {
public:
    virtual ~BaseFilter() = default;
    virtual AppRes Apply(Bmp& bmp) const = 0;
private:
};