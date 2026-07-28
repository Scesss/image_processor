#pragma once

#include "filters_factory/filters_factory.hpp"
#include "filters/crop_filter.hpp"
#include "filters/grayscale_filter.hpp"
#include "filters/negative_filter.hpp"
#include "filters/sharpening_filter.hpp"
#include "filters/edge_detection_filter.hpp"
#include "filters/gaussian_blur_filter.hpp"
#include "filters/my_filter.hpp"

void RegFilters(FiltersFactory& filters_factory);
