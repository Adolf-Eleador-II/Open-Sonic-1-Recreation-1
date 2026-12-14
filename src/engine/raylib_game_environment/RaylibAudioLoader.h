#ifndef OS1R_RAYLIBAUDIOLOADER_H
#define OS1R_RAYLIBAUDIOLOADER_H

#include "engine/core/game_enviroment/dj/AudioLoader.h"

class RaylibAudioLoader : public dj::AudioLoader {
public:
    std::unique_ptr<dj::Sound> loadSound(const std::string &soundFilePath) override;
    std::unique_ptr<dj::Music> loadMusic(const std::string &soundFilePath) override;
};

#endif // OS1R_RAYLIBAUDIOLOADER_H
