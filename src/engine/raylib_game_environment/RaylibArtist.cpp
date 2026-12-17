#include "RaylibArtist.h"
#include <string>
#include <raylib.h>

RaylibTexture::RaylibTexture(const void* tex) {
    if (tex != nullptr) {
        const auto* rlTex = static_cast<const Texture2D*>(tex);
        internal = new Texture2D(*rlTex);
    }
}

RaylibTexture::~RaylibTexture() {
    delete static_cast<Texture2D*>(internal);
}

RaylibTexture::RaylibTexture(RaylibTexture&& other) noexcept
    : internal(other.internal) {
    other.internal = nullptr;
}

RaylibTexture& RaylibTexture::operator=(RaylibTexture&& other) noexcept {
    if (this != &other) {
        delete static_cast<Texture2D*>(internal);
        internal = other.internal;
        other.internal = nullptr;
    }
    return *this;
}

RaylibArtist::RaylibArtist(void* renderWindow)
    : renderWindow_(renderWindow) {
    bgColor_ = new ::Color;
}

RaylibArtist::~RaylibArtist() {
    delete static_cast<::Color*>(bgColor_);
}

void RaylibArtist::setBackgroundColor(art::Color color) {
    *static_cast<::Color*>(bgColor_) = GetColor(color.rgba());
}

void RaylibArtist::drawTextureRect(const art::Texture &texture,
                                 art::Rect rect,
                                 art::Vector2D<float> pos,
                                 art::Artist::TransformProps transform) {
    drawSprite(
        {.texture = texture, .rect = rect, .offset = {.x = 0.f, .y = 0.f}}, pos,
        transform);
}

void RaylibArtist::drawSprite(const art::Sprite &sprite,
                            art::Vector2D<float> pos,
                            art::Artist::TransformProps transform) {
    const auto& rlWrapper = static_cast<const RaylibTexture&>(sprite.texture);
    auto* raylibTexturePtr = static_cast<Texture2D*>(rlWrapper.internal);
    const Texture2D& raylibTexture = *raylibTexturePtr;

    Rectangle spriteRect = {
        ((float)((int)(sprite.rect.x))), ((float)((int)(sprite.rect.y))),
        ((float)((int)(sprite.rect.width))), ((float)((int)(sprite.rect.height)))
    };
    
    float originX = (float)sprite.offset.x;
    float originY = (float)sprite.offset.y;
    
    if (transform.flipHorizontal){
        spriteRect.width *= -1.f;
        originX = sprite.rect.width - originX;
    }
    if (transform.flipVertical){
        spriteRect.height *= -1.f;
        originY = sprite.rect.height - originY;
    }

    Rectangle dstRect = {
        (float)((int)(pos.x)),
        (float)((int)(pos.y)),
        spriteRect.width * 1.f,
        spriteRect.height * 1.f
    };

    Color tint = WHITE;
    if (transform.blending.has_value()) {
        tint = GetColor(transform.blending->rgba());
    }

    DrawTexturePro(
        raylibTexture,
        spriteRect,
        dstRect,
        {originX, originY},
        transform.angle,
        tint
    );
}

void RaylibArtist::renderClear() {
    auto* target = static_cast<RenderTexture2D*>(renderWindow_);
    auto* bg = static_cast<::Color*>(bgColor_);
    
    BeginTextureMode(*target);
    ClearBackground(*bg);
}

void RaylibArtist::render() {
    EndTextureMode();

    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());
    float scale = fminf(screenW / WINDOW_WIDTH, screenH / WINDOW_HEIGHT);

    Rectangle destRect = {
        (screenW - WINDOW_WIDTH * scale) * 0.5f,
        (screenH - WINDOW_HEIGHT * scale) * 0.5f,
        WINDOW_WIDTH * scale,
        WINDOW_HEIGHT * scale
    };

    auto* target = static_cast<RenderTexture2D*>(renderWindow_);
    Rectangle sourceRect = {
        0.0f,
        0.0f,
        static_cast<float>(target->texture.width),
        -static_cast<float>(target->texture.height)
    };

    BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(target->texture, sourceRect, destRect, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    EndDrawing();
}

void RaylibArtist::drawText(const std::string &text,
                          art::Vector2D<float> pos,
                          const art::SpriteFont &font,
                          DrawTextProps props) {

    art::Vector2D<float> charPos = pos;

    auto onLetter = [&](char ch, std::optional<art::Sprite> spr,
                        const art::Vector2D<float> &p) {
        if (spr.has_value()) {
            drawSprite(spr.value(), {.x = charPos.x + p.x, .y = charPos.y});
            return;
        }

        DrawRectangle(
            charPos.x + p.x,
            charPos.y,
            font.spaceWidth(),
            font.lineHeight(),
            WHITE
        );
    };

    auto start = text.begin();
    while (start != text.end()) {
        auto rowStart = start;
        auto rowWidth = 0.0f;

        if (props.horizontalAlign != art::HorizontalAlign::LEFT) {
            auto calcWidth = [&rowWidth](char ch,
                                         std::optional<art::Sprite> spr,
                                         const art::Vector2D<float> &p) {
                rowWidth = p.x + spr->rect.width;
            };

            procTextRowAndReturnWidth(start, text.end(), font, calcWidth);

            if (props.horizontalAlign == art::HorizontalAlign::RIGHT) {
                charPos.x = pos.x - rowWidth;
            } else {
                charPos.x = pos.x - rowWidth / 2;
            }
        }

        start = procTextRowAndReturnWidth(start, text.end(), font, onLetter);

        charPos.x = pos.x;
        charPos.y += font.lineHeight();

        if (start != text.end()) {
            ++start;
        }
    }
}

std::string::const_iterator RaylibArtist::procTextRowAndReturnWidth(
    std::string::const_iterator startString,
    std::string::const_iterator endString, const art::SpriteFont &font,
    std::function<void(char letter, std::optional<art::Sprite> letterSpr,
                       const art::Vector2D<float> &pos)>
        onLetter) {

    art::Vector2D<float> charPos = {.x = 0, .y = 0};
    std::string::const_iterator chPtr;

    for (chPtr = startString; chPtr != endString && *chPtr != '\n'; chPtr++) {
        char ch = *chPtr;

        if (ch == ' ') {
            charPos.x += font.spaceWidth();

            continue;
        }

        if (!font.hasChar(ch)) {
            onLetter(ch, std::nullopt, charPos);

            continue;
        }

        auto &charSprite = font.getCharSprite(ch);

        onLetter(ch, charSprite, charPos);

        charPos.x += charSprite.rect.width;
    }

    return chPtr;
}

void RaylibArtist::drawRectangleRadius(art::Vector2D<float> radius,
                                     art::Vector2D<float> pos,
                                     DrawRectangleProps props) {
    Rectangle outlineRec = { pos.x, pos.y, radius.x * 2, radius.y * 2};
    Rectangle innerRec = { pos.x - radius.x, pos.y - radius.y, radius.x * 2.0f, radius.y * 2.0f };
    Vector2 origin = { static_cast<float>(radius.x), static_cast<float>(radius.y) };

    Color color = props.fillColor.has_value()
        ? GetColor(props.fillColor->rgba())
        : WHITE;
    Color outline = props.borderColor.has_value()
        ? GetColor(props.borderColor->rgba())
        : BLANK;
    
    if (props.borderThickness > 0.0f && outline.a > 0){
        DrawRectanglePro(outlineRec, origin, 0.0f, outline);
    }
    if (color.a > 0) {
        DrawRectanglePro(innerRec, origin, 0.0f, color);
    }
}