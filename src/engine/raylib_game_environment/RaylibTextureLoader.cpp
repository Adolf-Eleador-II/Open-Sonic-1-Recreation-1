#include "RaylibTextureLoader.h"

#include <format>
#include <iostream>
#include <raylib.h>

std::unique_ptr<art::Texture>
RaylibTextureLoader::loadFromFile(const std::string &path) {
    Texture2D tex = LoadTexture(path.c_str());

    auto isSuccessful = IsTextureValid(tex);

    if (!isSuccessful) {
        throw std::invalid_argument(std::format("Texture with path {} failed to load", path));
    }

    return std::unique_ptr<art::Texture>(new RaylibTexture(&tex));
}


std::unique_ptr<art::Texture>
RaylibTextureLoader::loadFromPixelBuffer(const std::vector<uint8_t> &pixelBuffer, size_t width) {
    constexpr int RGBA_WORD_SIZE = 4;
    auto height = (pixelBuffer.size() / RGBA_WORD_SIZE) / width;

    Image img = { 0 };
    img.data = (void*)pixelBuffer.data();
    img.width = width;
    img.height = height;
    img.mipmaps = 1;
    img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    Texture2D tex = LoadTextureFromImage(img);
    return std::unique_ptr<art::Texture>(new RaylibTexture(&tex));
}
