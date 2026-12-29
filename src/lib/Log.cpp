#include <cstdarg>
#include <cstdio>
#include <lib/Log.h>

void Log::printWarning(char const* const format, ...) {
    std::printf("\033[%dm", 33);

    va_list args;
    va_start(args, format);
    std::vprintf(format, args);
    va_end(args);

    std::printf("\033[0m");
}
