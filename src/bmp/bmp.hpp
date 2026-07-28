#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <cstdint>
#include <cmath>
#include <cstdlib>

#include "app_res/app_res.hpp"

#pragma pack(push, 1)

struct BITMAPFILEHEADER {
    int16_t bfType;
    int32_t bfSize;
    int16_t bfReserved1;
    int16_t bfReserved2;
    int32_t bfOffBits;
};

struct BITMAPINFOHEADER {
    uint32_t size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t size_image;
    int32_t x_pixels_per_meter;
    int32_t y_pixels_per_meter;
    uint32_t colors_used;
    uint32_t colors_important;
};

#pragma pack(pop)

class Bmp {
public:
    struct Rgb {
        float r = 0;
        float g = 0;
        float b = 0;
    };

    std::size_t GetWidth() const;
    std::size_t GetHeight() const;

    Rgb& GetPixel(size_t x, size_t y);
    const Rgb& GetPixel(std::size_t x, std::size_t y) const;

    AppRes Load(const std::string& path);
    AppRes Save(const std::string& path) const;

    void Resize(size_t width, size_t height);

    Bmp() = default;
    Bmp(size_t w, size_t h);
    void Swap(Bmp& other);

private:
    void SavePadding(std::ofstream& os, uint32_t padding_size) const;
    void SaveRgb(std::ofstream& os) const;
    void SaveHeaders(std::ofstream& os, const BITMAPFILEHEADER&, const BITMAPINFOHEADER&) const;
    void ReadRgb(std::ifstream& is, bool top_down);
    bool IsCorrectHeaders(const BITMAPFILEHEADER&,const BITMAPINFOHEADER&) const;
    uint8_t FloatToUint8(float x) const;
    size_t width_ = 0;
    size_t height_ = 0;
    std::vector<Rgb> data_;
};
