#include <windows.h>

// Agility SDK: tells the D3D12 loader to use bin/D3D12/D3D12Core.dll instead of the OS runtime.
// The loader reads these exports from the executable, so add_example compiles this file into every
// program built on the engine rather than into the engine library.
extern "C" {
__declspec(dllexport) extern const UINT D3D12SDKVersion = AGILITY_SDK_VERSION;
__declspec(dllexport) extern const char* D3D12SDKPath = ".\\D3D12\\";
}
