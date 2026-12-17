#include "RaylibGameEnvironment.h"
#include <raylib.h>

RaylibGameEnvironment::RaylibGameEnvironment()
    : renderWindow_(new RenderTexture2D{})
    , artist_(renderWindow_)
{}

RaylibGameEnvironment::~RaylibGameEnvironment() {
    auto* target = static_cast<RenderTexture2D*>(renderWindow_);
    UnloadRenderTexture(*target);
    delete target;
}

void RaylibGameEnvironment::init() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);
    auto* target = static_cast<RenderTexture2D*>(renderWindow_);
    *target = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetTextureFilter(target->texture, TEXTURE_FILTER_POINT);
}

void RaylibGameEnvironment::beginFrame() {
    input_.reset();
    artist_.renderClear();

    handleEvent();
}

void RaylibGameEnvironment::endFrame() {
    artist_.render();
    dj_.removeStoppedSounds();
}

bool RaylibGameEnvironment::isRunning() { return !WindowShouldClose(); }
void RaylibGameEnvironment::exitGame() { CloseWindow(); }

void RaylibGameEnvironment::handleEvent() {
    if (WindowShouldClose()) {
        CloseWindow();
        return;
    }

    int key = GetKeyPressed();
    while (key != 0) {
        handleKeyPressed(key);
        key = GetKeyPressed();
    }
}

void RaylibGameEnvironment::handleKeyPressed(int keyCode) {
    switch (keyCode) {
        case KEY_F: {
            currentWindowScale_++;
            if (currentWindowScale_ > (int)WindowScale::FULL_SCREEN) {
                currentWindowScale_ = (int)WindowScale::X1;
            }
            scaleWindow((WindowScale)currentWindowScale_);
            break;
        }
    }

    input_.press(keyCode);
}

void RaylibGameEnvironment::scaleWindow(WindowScale scale) {
    if (scale == WindowScale::FULL_SCREEN) {
        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();
        SetWindowSize(screenWidth,screenHeight);
        ToggleBorderlessWindowed();
    } else {
        auto intScale = (int)scale;
        int monitor = GetCurrentMonitor();
        int monitorW = GetMonitorWidth(monitor);
        int monitorH = GetMonitorHeight(monitor);

        if(scale == WindowScale::X1)
            ToggleBorderlessWindowed();
        SetWindowSize(WINDOW_WIDTH * intScale, WINDOW_HEIGHT * intScale);
        SetWindowPosition((monitorW - WINDOW_WIDTH * intScale) / 2, (monitorH - WINDOW_HEIGHT * intScale) / 2);
    }

    ClearBackground(RAYWHITE);
}