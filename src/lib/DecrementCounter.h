#pragma once

#include <lib/system.h>

template<class T>
class DecrementCounter : public Object {

    T _value;
    T _setValue;

public:
    DecrementCounter() {
        _value = 0;
        _setValue = 0;
    }

    void set(T setValue) {
        _setValue = setValue;
        _value = setValue;
    }

    void decreaseBy(T by) {
        _value -= by;
        if (_value < 0) {
            _value = 0;
        }
    }

    bool isExceeded() {
        return _value == 0;
    }

    void reset() {
        _value = _setValue;
    }
};
