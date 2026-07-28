#include "app.hpp"

#include "iostream"

void App::Init() {
    RegFilters(filters_factory);
}

AppRes App::Run(int argc, char **argv) {
    AppRes parse_res = parser.Parse(argc, argv);
    if (parse_res != AppRes::Ok) {
        return parse_res;
    }
    AppRes load_res = bmp.Load(parser.GetInputFile());
    if (load_res != AppRes::Ok) {
        return load_res;
    }
    AppRes pipeline_res = filters_factory.MakePipeline(parser.GetFilters(), pipeline);
    if (pipeline_res != AppRes::Ok) {
        return pipeline_res;
    }
    pipeline.Apply(bmp);
    AppRes save_res = bmp.Save(parser.GetOutPutFile());
    if (save_res != AppRes::Ok) {
        return save_res;
    }
    return AppRes::Ok;
}
