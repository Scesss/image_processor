#pragma once

#include "parser/parser.hpp"
#include "pipeline/pipeline.hpp"
#include "app_res/app_res.hpp"

class FiltersFactory {
public:
    using PFunFilterCreator = BaseFilter* (*) (const Parser::FilterDescr& fd);
    AppRes MakePipeline(const std::vector<Parser::FilterDescr>& filters, Pipeline &p);
    void RegisterFilterCreator(const std::string& filterName, PFunFilterCreator filterCreator);
private:
    AppRes MakeFilter(const Parser::FilterDescr& fd, BaseFilter*& x);
    std::unordered_map<std::string, PFunFilterCreator> filter_creator_mapping_;
};