#include <lib/input/Keyboard.h>
#include <lib/windows.h>

class KeyboardKeys {

public:
    inline static const unsigned char left = 0x25;
    inline static const unsigned char up = 0x26;
    inline static const unsigned char right = 0x27;
    inline static const unsigned char down = 0x28;
    inline static const unsigned char enter = 0x0D;
    inline static const unsigned char space = 0x20;
    inline static const unsigned char escape = 0x1B;
    inline static const unsigned char backspace = 0x08;
};

void Keyboard::updatePressedKeys() {
    Assert::isTrue(GetKeyboardState(_winKeyStates.getItemsPointer()));
    _pressedKeys[(int)Keys::number0] = isKeyboardKeyPressed('0');
    _pressedKeys[(int)Keys::number1] = isKeyboardKeyPressed('1');
    _pressedKeys[(int)Keys::number2] = isKeyboardKeyPressed('2');
    _pressedKeys[(int)Keys::number3] = isKeyboardKeyPressed('3');
    _pressedKeys[(int)Keys::number4] = isKeyboardKeyPressed('4');
    _pressedKeys[(int)Keys::number5] = isKeyboardKeyPressed('5');
    _pressedKeys[(int)Keys::number6] = isKeyboardKeyPressed('6');
    _pressedKeys[(int)Keys::number7] = isKeyboardKeyPressed('7');
    _pressedKeys[(int)Keys::number8] = isKeyboardKeyPressed('8');
    _pressedKeys[(int)Keys::number9] = isKeyboardKeyPressed('9');
    _pressedKeys[(int)Keys::a] = isKeyboardKeyPressed('A');
    _pressedKeys[(int)Keys::d] = isKeyboardKeyPressed('D');
    _pressedKeys[(int)Keys::e] = isKeyboardKeyPressed('E');
    _pressedKeys[(int)Keys::q] = isKeyboardKeyPressed('Q');
    _pressedKeys[(int)Keys::r] = isKeyboardKeyPressed('R');
    _pressedKeys[(int)Keys::s] = isKeyboardKeyPressed('S');
    _pressedKeys[(int)Keys::w] = isKeyboardKeyPressed('W');
    _pressedKeys[(int)Keys::z] = isKeyboardKeyPressed('Z');
    _pressedKeys[(int)Keys::left] = isKeyboardKeyPressed(KeyboardKeys::left);
    _pressedKeys[(int)Keys::up] = isKeyboardKeyPressed(KeyboardKeys::up);
    _pressedKeys[(int)Keys::right] = isKeyboardKeyPressed(KeyboardKeys::right);
    _pressedKeys[(int)Keys::down] = isKeyboardKeyPressed(KeyboardKeys::down);
    _pressedKeys[(int)Keys::enter] = isKeyboardKeyPressed(KeyboardKeys::enter);
    _pressedKeys[(int)Keys::space] = isKeyboardKeyPressed(KeyboardKeys::space);
    _pressedKeys[(int)Keys::escape] = isKeyboardKeyPressed(KeyboardKeys::escape);
    _pressedKeys[(int)Keys::backspace] = isKeyboardKeyPressed(KeyboardKeys::backspace);
}

bool Keyboard::isKeyboardKeyPressed(unsigned char key) {
    return (_winKeyStates[key] & 128) > 0;
}
