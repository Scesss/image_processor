#include "pipeline.hpp"

Pipeline::~Pipeline() {
    Reset();
}

void Pipeline::Add(BaseFilter* f) {
    filters_.push_back(f);
}

AppRes Pipeline::Apply(Bmp& bmp) const {
    for (BaseFilter* f : filters_) {
        if (f == nullptr) {
            return AppRes::BadFomatFilter;
        }
        f->Apply(bmp);
    }
    return AppRes::Ok;
}

void Pipeline::Reset() {
    for (BaseFilter* f : filters_) {
        delete f;
    }
    filters_.clear();
}
