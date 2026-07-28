#include "filters_factory.hpp"

void FiltersFactory::RegisterFilterCreator(const std::string& filterName, PFunFilterCreator filterCreator) {
    filter_creator_mapping_.emplace(filterName, filterCreator);
}

AppRes FiltersFactory::MakeFilter(const Parser::FilterDescr& fd, BaseFilter*& x) {
    auto it = filter_creator_mapping_.find(fd.name);
    if (it == filter_creator_mapping_.end()) {
        return AppRes::IncorrectFilterName;
    }
    x = (it->second)(fd);
    if (x == nullptr) {
        return AppRes::IncorrectFilterParameters;
    }
    return AppRes::Ok;
}

AppRes FiltersFactory::MakePipeline(const std::vector<Parser::FilterDescr>& filters, Pipeline& p) {
    p.Reset();
    for (const auto& fd : filters) {
        BaseFilter* x = nullptr;
        AppRes make_filer_res = MakeFilter(fd, x);
        if (make_filer_res != AppRes::Ok) {
            return make_filer_res;
        }
        p.Add(x);
    }
    return AppRes::Ok;
}
