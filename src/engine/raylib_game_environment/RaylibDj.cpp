#include "RaylibDj.h"

void RaylibDj::playSound(dj::Sound &snd) {
    auto& raylibSound = (RaylibSound&)snd;

    auto& a = sndList_.emplace_back(raylibSound.buffer);

    float vol = (float)masterVolume_ / 100.f;

    a.setVolume(vol);
    a.play();
}

void RaylibDj::stopSound(dj::Sound &snd) {}

void RaylibDj::playMusic(dj::Music &mus) {
    auto& raylibMusic = (RaylibMusic&)mus;

    float vol = (float)masterVolume_ / 100.f;

    raylibMusic.music.setVolume(vol);
    raylibMusic.music.play();
}

void RaylibDj::stopMusic(dj::Music &mus) {
    auto& raylibMusic = (RaylibMusic&)mus;

    raylibMusic.music.stop();
}

void RaylibDj::removeStoppedSounds() {
    sndList_.remove_if([&](sf::Sound &item) {
        return item.getStatus() == sf::SoundSource::Stopped;
    });
}