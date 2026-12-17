#ifndef OS1R_RAYLIBARTIST_H
#define OS1R_RAYLIBARTIST_H

#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"
#include <functional>
#include <optional>

struct RaylibTexture : public art::Texture {
    explicit RaylibTexture(const void* tex); // rl::Texture2D
    ~RaylibTexture() override;

    RaylibTexture(const RaylibTexture&) = delete;
    RaylibTexture& operator=(const RaylibTexture&) = delete;

    RaylibTexture(RaylibTexture&& other) noexcept;
    RaylibTexture& operator=(RaylibTexture&& other) noexcept;

    void* internal = nullptr; // rl::Texture2D
};

class RaylibArtist : public art::Artist {
public:
    explicit RaylibArtist(void* renderWindow); // rl::RenderTexture2D
    ~RaylibArtist() override;
    
    RaylibArtist(const RaylibArtist&) = delete;
    RaylibArtist& operator=(const RaylibArtist&) = delete;

    void setBackgroundColor(art::Color color) override;

    void drawTextureRect(const art::Texture &texture,
                         art::Rect rect, art::Vector2D<float> pos,
                         art::Artist::TransformProps transform = {
                             .scale = {.x = 1.f, .y = 1.f}}) override;

    void drawSprite(const art::Sprite &sprite,
                    art::Vector2D<float> pos,
                    art::Artist::TransformProps transform = {
                        .scale = {.x = 1.f, .y = 1.f}}) override;

    void drawText(const std::string &text, art::Vector2D<float> pos,
                  const art::SpriteFont &font, DrawTextProps props = {}) override;

    void drawRectangleRadius(art::Vector2D<float> radius,
                             art::Vector2D<float> pos,
                             DrawRectangleProps props = {}) override;

    void renderClear();
    void render();

private:
    void* renderWindow_; // rl::RenderTexture2D
    void* bgColor_;
    static constexpr int WINDOW_WIDTH = 426;
    static constexpr int WINDOW_HEIGHT = 240;

private:
    std::string::const_iterator procTextRowAndReturnWidth(
        std::string::const_iterator startString,
        std::string::const_iterator endString,
        const art::SpriteFont &font,
        std::function<void(char letter,
                           std::optional<art::Sprite> letterSpr,
                           const art::Vector2D<float> &pos)>
            onLetter);
};

#endif // OS1R_RAYLIBARTIST_H
