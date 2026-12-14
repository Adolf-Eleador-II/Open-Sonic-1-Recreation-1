#ifndef OS1R_RAYLIBTEXTURELOADER_H
#define OS1R_RAYLIBTEXTURELOADER_H

#include "RaylibArtist.h"
#include "engine/core/game_enviroment/artist/TextureLoader.h"

class RaylibTextureLoader : public resource_store::TextureLoader {
public:
    std::unique_ptr<art::Texture>
    loadFromFile(const std::string &path) override;
    std::unique_ptr<art::Texture>
    loadFromPixelBuffer(const std::vector<uint8_t> &pixelBuffer,
                        size_t width) override;
};

#endif // OS1R_RAYLIBTEXTURELOADER_H
