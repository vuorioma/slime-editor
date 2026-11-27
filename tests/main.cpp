#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <cstdarg>
#include <cstdio>
#include <stdexcept>

// The engine's Fatal shows a message box and exits; under test it throws, so CHECK_NOTHROW sees it.
[[noreturn]] void Fatal(const char* fmt, ...) {
    char message[2048];
    va_list args;
    va_start(args, fmt);
    vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);
    throw std::runtime_error(message);
}
