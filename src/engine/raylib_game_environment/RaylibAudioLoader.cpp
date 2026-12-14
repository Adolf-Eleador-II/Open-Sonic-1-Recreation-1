#include "RaylibAudioLoader.h"

#include "RaylibDj.h"

std::unique_ptr<dj::Sound>
RaylibAudioLoader::loadSound(const std::string &soundFilePath) {
    auto res = std::make_unique<RaylibSound>();

    res->buffer.loadFromFile(soundFilePath);

    return std::move(res);
}

std::unique_ptr<dj::Music>
RaylibAudioLoader::loadMusic(const std::string &soundFilePath) {
    auto res = std::make_unique<RaylibMusic>();

    res->music.openFromFile(soundFilePath);

    return std::move(res);
}
