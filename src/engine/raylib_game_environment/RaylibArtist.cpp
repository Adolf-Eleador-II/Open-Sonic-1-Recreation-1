#include "RaylibArtist.h"
#include "SFML/Graphics/Color.hpp"
#include <string>

RaylibArtist::RaylibArtist(sf::RenderWindow &renderWindow)
    : renderWindow_(renderWindow) {}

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

    sf::Texture &raylibTexture = ((RaylibTexture &)sprite.texture).internal;

    sf::IntRect raylibSpriteRect((int)sprite.rect.x, (int)sprite.rect.y,
                               (int)sprite.rect.width, (int)sprite.rect.height);

    sf::Sprite raylibSprite(raylibTexture, raylibSpriteRect);

    if (transform.blending.has_value()) {
        raylibSprite.setColor(sf::Color(transform.blending->rgba()));
    }

    raylibSprite.setPosition(pos.x, pos.y);
    raylibSprite.setRotation(transform.angle);

    sf::Vector2f raylibScale(1, 1);
    raylibScale.x *= (transform.flipHorizontal) ? -1.f : 1.f;
    raylibScale.y *= (transform.flipVertical) ? -1.f : 1.f;
    raylibSprite.setOrigin(sprite.offset.x, sprite.offset.y);
    raylibSprite.setScale(raylibScale);

    renderWindow_.draw(raylibSprite);
}

void RaylibArtist::render() { renderWindow_.display(); }

void RaylibArtist::renderClear() { renderWindow_.clear(bgColor_); }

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

        sf::RectangleShape emptyChRect(
            sf::Vector2f(font.spaceWidth(), font.lineHeight()));

        emptyChRect.setFillColor(sf::Color::White);
        emptyChRect.setPosition(charPos.x + p.x, charPos.y);

        renderWindow_.draw(emptyChRect);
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
    sf::RectangleShape rs;

    rs.setPosition(pos.x, pos.y);
    rs.setOrigin(radius.x, radius.y);
    rs.setSize(sf::Vector2f(radius.x * 2, radius.y * 2));

    sf::Color color = props.fillColor.has_value()
                          ? sf::Color(props.fillColor->rgba())
                          : sf::Color::White;
    sf::Color outline = props.borderColor.has_value()
                            ? sf::Color(props.borderColor->rgba())
                            : sf::Color::Transparent;

    rs.setFillColor(color);
    rs.setOutlineColor(outline);
    rs.setOutlineThickness(props.borderThickness);

    renderWindow_.draw(rs);
}