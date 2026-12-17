#pragma once

#include "InputMgr.h"
#include <raylib.h>

bool InputMgr::isKeyLeft() {
    return IsKeyDown(KEY_LEFT);
}
bool InputMgr::isKeyRight() {
    return IsKeyDown(KEY_RIGHT);
}
bool InputMgr::isKeyUp() {
    return IsKeyDown(KEY_UP);
}
bool InputMgr::isKeyDown() {
    return IsKeyDown(KEY_DOWN);
}
bool InputMgr::isKeyAction() {
    return IsKeyDown(KEY_Z) || IsKeyDown(KEY_KP_1);
}
bool InputMgr::isKeySpindash() {
    return IsKeyDown(KEY_X) || IsKeyDown(KEY_KP_2);
}
bool InputMgr::isKeyDebug() {
    return IsKeyDown(KEY_C) || IsKeyDown(KEY_KP_3);
}

bool InputMgr::isKey(InputKey k) {
    switch (k) {

    case InputKey::LEFT:
        return IsKeyDown(KEY_LEFT);
    case InputKey::RIGHT:
        return IsKeyDown(KEY_RIGHT);
    case InputKey::UP:
        return IsKeyDown(KEY_UP);
    case InputKey::DOWN:
        return IsKeyDown(KEY_DOWN);
    case InputKey::ACTION:
        return IsKeyDown(KEY_Z);
    case InputKey::SPINDASH:
        return IsKeyDown(KEY_X);
    case InputKey::SELECT:
        return IsKeyDown(KEY_Z);
    case InputKey::DEBUG_MENU:
        return IsKeyDown(KEY_D);
    case InputKey::START:
        return IsKeyDown(KEY_ENTER);
    case InputKey::SCENE_RESTART:
        return IsKeyDown(KEY_R);
    case InputKey::GAME_RESTART:
        return IsKeyDown(KEY_F2);
    }
}

void InputMgr::press(int keyCode) {
    switch (keyCode) {
    case KEY_LEFT:
        setPressed(InputKey::LEFT);
        break;
    case KEY_RIGHT:
        setPressed(InputKey::RIGHT);
        break;
    case KEY_UP:
        setPressed(InputKey::UP);
        break;
    case KEY_DOWN:
        setPressed(InputKey::DOWN);
        break;
    case KEY_Z:
        setPressed(InputKey::SELECT);
        break;
    case KEY_R:
        setPressed(InputKey::SCENE_RESTART);
        break;
    case KEY_F2:
        setPressed(InputKey::GAME_RESTART);
        break;
    case KEY_ENTER:
        setPressed(InputKey::START);
        break;
    }
}


bool InputMgr::isKeyPressed(InputKey k) {
    return isKeyboardPressed_[(int)k];
}

bool InputMgr::isKeyReleased(InputKey k) {
    return isKeyboardReleased_[(int)k];
}

void InputMgr::reset() {
    for (int i = 0; i < (int)InputKey::LENGTH_; i++) {
        isKeyboardPressed_[i] = false;
        isKeyboardReleased_[i] = false;
    }
}

void InputMgr::setPressed(InputKey k) { isKeyboardPressed_[(int)k] = true; }
void InputMgr::setReleased(InputKey k) { isKeyboardReleased_[(int)k] = true; }
