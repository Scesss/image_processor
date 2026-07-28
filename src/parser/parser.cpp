#include "parser.hpp"

AppRes Parser::Parse(int argc, char **argv) {
    Clear();
    size_t i = 0;
    program_name_ = argv[i++];
    if (i >= argc) {
        return AppRes::InputFileNotAs;
    }
    input_file_ = argv[i++];
    if (input_file_.empty()) {
        return AppRes::InputFileNotAs;
    }
    if (i >= argc) {
        return AppRes::OutputFileNotAs;
    }
    output_file_ = argv[i++];
    if (output_file_.empty()) {
        return AppRes::OutputFileNotAs;
    }
    return ParseFilters(i, argc, argv);
}

AppRes Parser::ParseFilters(size_t i, int argc, char** argv) {
    FilterDescr cur;

    while (i < argc) {
        std::string w = argv[i];
        if (w.empty()) {
            i++;
            continue;
        }
        if (IsFilterName(w)) {
            if (!cur.Empty()) {
                filters_.push_back(cur);
                cur.Clear();
            }
            cur.name = w.substr(1);
            if (cur.Empty()) {
                return AppRes::FilterDescrNotAs;
            }
            i++;
            continue;
        }

        if (cur.Empty()) {
            return AppRes::FilterDescrNotAs;
        }
        cur.params.push_back(w);
        i++;
    }

    if (!cur.Empty()) {
        filters_.push_back(cur);
    }
    return AppRes::Ok;
}

bool Parser::IsFilterName(const std::string& s) const {
    return !s.empty() && s[0] == '-';
}

void Parser::Clear() {
    program_name_.clear();
    input_file_.clear();
    output_file_.clear();
    filters_.clear();
}

const std::string& Parser::GetInputFile() const {
    return input_file_;
}

const std::string& Parser::GetOutPutFile() const {
    return output_file_;
}

const std::vector<Parser::FilterDescr> &Parser::GetFilters() const {
    return filters_;
}

const std::string& Parser::GetProgramName() const {
    return program_name_;
}

bool Parser::FilterDescr::Empty() const {
    return name.empty() && params.empty();
}

void Parser::FilterDescr::Clear() {
    name.clear();
    params.clear();
}
