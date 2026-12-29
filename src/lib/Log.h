#pragma once

#include <lib/system.h>

class Log : public Object {

public:
    static void printWarning(char const* const format, ...);
};
