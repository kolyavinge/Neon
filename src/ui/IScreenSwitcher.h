#pragma once

#include <ui/Screens.h>

class IScreenSwitcher {

public:
    virtual ~IScreenSwitcher() {}
    virtual void switchTo(Screens screen) = 0;
};
