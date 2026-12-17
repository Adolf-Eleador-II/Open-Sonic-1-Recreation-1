#pragma once

enum class InputKey : int {
    LEFT,
    RIGHT,
    UP,
    DOWN,
    ACTION,
    SPINDASH,
    SELECT,
    DEBUG_MENU,
    START,
    SCENE_RESTART,
    GAME_RESTART,
    LENGTH_,
};

struct IInputMgr {
    virtual bool isKeyLeft() = 0;
    virtual bool isKeyRight() = 0;
    virtual bool isKeyUp() = 0;
    virtual bool isKeyDown() = 0;
    virtual bool isKeyAction() = 0;
    virtual bool isKeySpindash() = 0;
    virtual bool isKeyDebug() = 0;

    virtual bool isKey(InputKey k) = 0;
    virtual bool isKeyPressed(InputKey k) = 0;
    virtual bool isKeyReleased(InputKey k) = 0;

    virtual ~IInputMgr() = default;
};

class InputMgr : public IInputMgr {
public:
    bool isKeyLeft() override;
    bool isKeyRight() override;
    bool isKeyUp() override;
    bool isKeyDown() override;
    bool isKeyAction() override;
    bool isKeySpindash() override;
    bool isKeyDebug() override;

    bool isKey(InputKey k) override;
    void press(int keyCode);

    bool isKeyPressed(InputKey k) override;
    bool isKeyReleased(InputKey k) override;

    void reset();
    void setPressed(InputKey k);
    void setReleased(InputKey k);

private:
    bool isKeyboardPressed_[(int)InputKey::LENGTH_] = {};
    bool isKeyboardReleased_[(int)InputKey::LENGTH_] = {};
};