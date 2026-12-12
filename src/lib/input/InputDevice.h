#pragma once

#include <lib/system.h>

enum class Keys {
    up,
    down,
    left,
    right,
    a,
    d,
    e,
    q,
    r,
    s,
    w,
    z,
    number1,
    number2,
    number3,
    number4,
    number5,
    number6,
    number7,
    number8,
    number9,
    number0,
    space,
    enter,
    escape,
    backspace,
    button1,
    button2,
    button3,
    button4,
    button5,
    button6,
    button7,
    button8,
    start,
    select,
    _count
};

enum class KeyStates {
    unpressed,
    pressed,
    held,
    released
};

class InputDevice : public Object {

    Array<KeyStates, Keys::_count> _keyStates;

public:
    InputDevice();
    bool isKeyUnpressed(Keys key);
    bool isKeyPressed(Keys key);
    bool isKeyHeld(Keys key);
    bool isKeyPressedOrHeld(Keys key);
    bool isKeyReleased(Keys key);
    void update();

protected:
    Array<bool, Keys::_count> _pressedKeys;

    virtual void updatePressedKeys() = 0;
};
