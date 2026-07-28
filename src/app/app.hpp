#pragma once

#include <iostream>

#include "parser/parser.hpp"
#include "bmp/bmp.hpp"
#include "filters_factory/filters_factory.hpp"
#include "filters_factory/reg_filters.hpp"

class App {
public:
    void Init();
    AppRes Run(int argc, char** argv);
private:
    Parser parser;
    Bmp bmp;
    FiltersFactory filters_factory;
    Pipeline pipeline;
    std::string text_error;
};
