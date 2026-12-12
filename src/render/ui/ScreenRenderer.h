#pragma once

#include <lib/system.h>

class ScreenRenderer : public Object {

public:
    virtual void render() = 0;
};
