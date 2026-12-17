#ifndef OS1R_RAYLIBGAMEENVIRONMENT_H
#define OS1R_RAYLIBGAMEENVIRONMENT_H

#include "RaylibArtist.h"
#include "RaylibAudioLoader.h"
#include "RaylibDj.h"
#include "RaylibTextureLoader.h"

#include "engine/core/game_enviroment/GameEnvironment.h"
#include "engine/core/game_enviroment/InputMgr.h"

class RaylibGameEnvironment : public GameEnvironment {
private:
    static constexpr int WINDOW_WIDTH = 426;
    static constexpr int WINDOW_HEIGHT = 240;
    static constexpr char WINDOW_TITLE[] = "OS1R / Raylib";

public:
    explicit RaylibGameEnvironment();
    ~RaylibGameEnvironment() override;

    void init() override;
    void beginFrame() override;
    void endFrame() override;

    inline bool isRunning() override;

    inline void exitGame() override;

    art::Artist &artist() override { return artist_; }
    dj::Dj &dj() override { return dj_; }

    IInputMgr &input() override { return input_; }
    resource_store::TextureLoader &textureLoader() override {
        return textureLoader_;
    }
    dj::AudioLoader &audioLoader() override { return audioLoader_; }

    RaylibArtist &raylibArtist() { return artist_; }

private:
    void* renderWindow_; // rl::RenderTexture2D
    RaylibArtist artist_;
    RaylibTextureLoader textureLoader_;
    InputMgr input_;
    RaylibDj dj_;
    RaylibAudioLoader audioLoader_;

    enum class WindowScale { X1 = 1, X2, X3, FULL_SCREEN };

    int currentWindowScale_ = 1;

private:
    void handleEvent();
    void handleKeyPressed(int keyCode);

    void scaleWindow(WindowScale scale);
};

#endif // OS1R_RAYLIBGAMEENVIRONMENT_H
