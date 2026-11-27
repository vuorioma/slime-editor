#pragma once

#include <windows.h>
#include <wrl/client.h>

#include <cstdint>
#include <vector>

using Microsoft::WRL::ComPtr;

[[noreturn]] void Fatal(const char* fmt, ...);

#define CHECK_HR(expr)                                                                         \
    do {                                                                                       \
        HRESULT hr_ = (expr);                                                                  \
        if (FAILED(hr_)) Fatal("%s failed (0x%08X) at %s:%d", #expr, (unsigned)hr_, __FILE__, __LINE__); \
    } while (0)
