#pragma once

#include <string>
#include <vector>

#include "app_res/app_res.hpp"

class Parser {
public:
    struct FilterDescr {
        std::string name;
        std::vector<std::string> params;
        void Clear();
        bool Empty() const;
    };

    AppRes Parse(int argc, char** argv);
    const std::string& GetProgramName() const;
    const std::string& GetInputFile() const;
    const std::string& GetOutPutFile() const;
    const std::vector<FilterDescr>& GetFilters() const;

private:
    void Clear();
    AppRes ParseFilters(size_t i, int argc, char** argv);
    bool IsFilterName(const std::string& s) const;

    std::string program_name_;
    std::string input_file_;
    std::string output_file_;
    std::vector<FilterDescr> filters_;
};