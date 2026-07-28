cmake_minimum_required(VERSION 3.16)
project(image_processor)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE IMAGE_PROCESSOR_SOURCES
        src/*.cpp
)

add_executable(image_processor ${IMAGE_PROCESSOR_SOURCES}
        src/filters/non_matrix_filter.hpp
        src/filters/grayscale_filter.cpp
        src/filters/grayscale_filter.hpp
        src/filters/negative_filter.cpp
        src/filters/negative_filter.hpp
        src/filters/crop_filter.cpp
        src/filters/crop_filter.hpp
        src/filters/sharpening_filter.cpp
        src/filters/sharpening_filter.hpp
        src/filters/edge_detection_filter.cpp
        src/filters/edge_detection_filter.hpp
        src/filters/gaussian_blur_filter.cpp
        src/filters/gaussian_blur_filter.hpp
        src/filters_factory/reg_filters.cpp
        src/filters_factory/reg_filters.hpp
        src/app_res/app_res.hpp
        src/filters/my_filter.cpp
        src/filters/my_filter.hpp)

target_include_directories(image_processor PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/src/parser
        ${CMAKE_CURRENT_SOURCE_DIR}/src/pipeline
        ${CMAKE_CURRENT_SOURCE_DIR}/src/filters_factory
)
