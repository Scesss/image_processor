#include "reg_filters.hpp"

void RegFilters(FiltersFactory& filters_factory) {
    filters_factory.RegisterFilterCreator("crop", &CreateCropFilterFromCmdArgs);
    filters_factory.RegisterFilterCreator("gs", &CreateGrayscaleFilterFromCmdArgs);
    filters_factory.RegisterFilterCreator("neg", &CreateNegativeFilterFromCmdArgs);
    filters_factory.RegisterFilterCreator("sharp", &CreateSharpeningFilterFromCmdArgs);
    filters_factory.RegisterFilterCreator("edge", &CreateEdgeDetectionFilterFromCmdArgs);
    filters_factory.RegisterFilterCreator("blur", &CreateGaussianBlurFilterFromCmdArgs);
    filters_factory.RegisterFilterCreator("myFilter", &CreateMyFilterFilterFromCmdArgs);
}
