#include "bmp.hpp"

std::size_t Bmp::GetHeight() const {
    return height_;
}

std::size_t Bmp::GetWidth() const {
    return width_;
}

Bmp::Rgb &Bmp::GetPixel(size_t x, size_t y) {
    if (y >= height_ || x >= width_) {
        throw std::out_of_range("Bmp::GetPixel out of range");
    }
    return data_[y * width_ + x];
}

const Bmp::Rgb &Bmp::GetPixel(std::size_t x, std::size_t y) const {
    if (y >= height_ || x >= width_) {
        throw std::out_of_range("Bmp::GetPixel out of range");
    }
    return data_[y * width_ + x];
}

AppRes Bmp::Load(const std::string &path) {
    std::ifstream is(path, std::ios::binary);
    if (!is) {
        return AppRes::BadPathInputFile;
    }

    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;

    is.read(reinterpret_cast<char*>(&file_header), sizeof(file_header));
    is.read(reinterpret_cast<char*>(&info_header), sizeof(info_header));
    if (!is) {
        return AppRes::BadPathInputFile;
    }

    if (!IsCorrectHeaders(file_header, info_header)) {
        return AppRes::BadFormatInputFile;
    }

    if (file_header.bfOffBits < static_cast<int32_t>(sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER))) {
        return AppRes::BadFormatInputFile;
    }

    width_ = static_cast<uint32_t>(info_header.width);
    height_ = static_cast<uint32_t>(std::abs(info_header.height));
    data_.assign(width_ * height_, {0.0f, 0.0f, 0.0f});

    is.seekg(file_header.bfOffBits);
    if (!is) {
        return AppRes::BadPathInputFile;
    }

    ReadRgb(is, info_header.height < 0);
    if (!is) {
        return AppRes::BadPathInputFile;
    }

    return AppRes::Ok;
}

bool Bmp::IsCorrectHeaders(const BITMAPFILEHEADER& file_header, const BITMAPINFOHEADER& info_header) const {
    if (file_header.bfType != 0x4D42) {
        return false;
    } else if (info_header.size != 40u) {
        return false;
    } else if (info_header.planes != 1u) {
        return false;
    } else if (info_header.bit_count != 24) {
        return false;
    } else if (info_header.compression != 0) {
        return false;
    } else if (info_header.width <= 0) {
        return false;
    } else if (info_header.height == 0) {
        return false;
    }
    return true;
}

void Bmp::ReadRgb(std::ifstream &is, bool top_down) {
    uint32_t row_size = width_ * 3u;
    uint32_t padding = (4u - (row_size % 4u)) % 4u;;

    for (uint32_t y = 0; y < height_; ++y) {
        uint32_t image_y = top_down ? y : height_ - 1 - y;

        for (uint32_t x = 0; x < width_; ++x) {
            uint8_t blue, green, red;
            is.read(reinterpret_cast<char*>(&blue), 1);
            if (!is) {
                return;
            }
            is.read(reinterpret_cast<char*>(&green), 1);
            if (!is) {
                return;
            }
            is.read(reinterpret_cast<char*>(&red), 1);
            if (!is) {
                return;
            }
            GetPixel(x, image_y).r = red / 255.0f;
            GetPixel(x, image_y).g = green / 255.0f;
            GetPixel(x, image_y).b = blue / 255.0f;
        }
        is.seekg(padding, std::ios::cur);
        if (!is) {
            return;
        }
    }
}

AppRes Bmp::Save(const std::string &path) const {
    std::ofstream os(path, std::ios::binary);
    if (!os) {
        return AppRes::BadPathOutputFile;
    }

    const uint32_t row_size   = static_cast<uint32_t>(width_) * 3u;
    const uint32_t padding    = (4u - (row_size % 4u)) % 4u;
    const uint32_t stride     = row_size + padding;
    const uint32_t pixel_bytes= stride * static_cast<uint32_t>(height_);

    BITMAPFILEHEADER file_header;
    file_header.bfType = 0x4D42;
    file_header.bfOffBits = static_cast<int32_t>(sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER));
    file_header.bfSize = static_cast<int32_t>(file_header.bfOffBits + pixel_bytes);
    file_header.bfReserved1 = 0;
    file_header.bfReserved2 = 0;

    BITMAPINFOHEADER info_header{};
    info_header.size = 40u;
    info_header.width = width_;
    info_header.height = static_cast<int32_t>(height_);
    info_header.planes = 1u;
    info_header.bit_count = 24u;
    info_header.compression = 0u;
    info_header.size_image = pixel_bytes;
    info_header.x_pixels_per_meter = 2835;
    info_header.y_pixels_per_meter = 2835;
    info_header.colors_used = 0;
    info_header.colors_important = 0;

    SaveHeaders(os, file_header, info_header);
    if (!os) {
        return AppRes::BadPathOutputFile;
    }
    SaveRgb(os);
    if (!os) {
        return AppRes::BadPathOutputFile;
    }
    return AppRes::Ok;
}

void Bmp::SaveHeaders(std::ofstream& os, const BITMAPFILEHEADER& file_header, const BITMAPINFOHEADER& info_header) const {
    os.write(reinterpret_cast<const char*>(&file_header), sizeof(file_header));
    os.write(reinterpret_cast<const char*>(&info_header), sizeof(info_header));
}

void Bmp::SaveRgb(std::ofstream& os) const {
    const uint32_t row_size = static_cast<uint32_t>(width_) * 3u;
    const uint32_t padding  = (4u - (row_size % 4u)) % 4u;

    for (uint32_t y = 0; y < height_; ++y) {
        const uint32_t image_y = height_ - 1 - y;

        for (uint32_t x = 0; x < width_; ++x) {
            const Rgb& rgb = GetPixel(x, image_y);

            uint8_t blue = FloatToUint8(rgb.b);
            uint8_t green = FloatToUint8(rgb.g);
            uint8_t red = FloatToUint8(rgb.r);

            os.write(reinterpret_cast<const char*>(&blue), 1);
            if (!os) {
                return;
            }
            os.write(reinterpret_cast<const char*>(&green), 1);
            if (!os) {
                return;
            }
            os.write(reinterpret_cast<const char*>(&red), 1);
            if (!os) {
                return;
            }
        }

        SavePadding(os, padding);
        if (!os) {
            return;
        }
    }
}

void Bmp::SavePadding(std::ofstream& os, uint32_t padding_size) const {
    for (uint32_t i = 0; i < padding_size; ++i) {
        uint8_t padding_byte = 0;
        os.write(reinterpret_cast<const char*>(&padding_byte), 1);
        if (!os) {
            return;
        }
    }
}

uint8_t Bmp::FloatToUint8(float x) const {
    if (x >= 1.0f) {
        return 255;
    } else if (x <= 0.0f) {
        return 0;
    }
    return static_cast<uint8_t>(x * 255.0f);
}

void Bmp::Resize(size_t new_width, size_t new_height) {
    if (new_width == width_ && new_height == height_) {
        return;
    }

    std::vector<Rgb> new_data(new_width * new_height);

    const size_t cp_width = std::min(new_width, width_);
    const size_t cp_height = std::min(new_height, height_);

    for (size_t y = 0; y < cp_height; y++) {
        for (size_t x = 0; x < cp_width; x++) {
            new_data[y * new_width + x] = GetPixel(x, y);
        }
    }

    width_ = new_width;
    height_ = new_height;
    std::swap(new_data, data_);
}

Bmp::Bmp(size_t w, size_t h): width_(w), height_(h), data_(width_ * height_) {
}

void Bmp::Swap(Bmp &other) {
    std::swap(data_, other.data_);
    std::swap(width_, other.width_);
    std::swap(height_, other.height_);
}
