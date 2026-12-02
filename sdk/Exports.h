#pragma once

#include "IModule.h"
#include "ILoggert.h"
#include "Arch.h"
#ifdef X64
#pragma comment(lib, "TwinkieX64.lib")
#else
#pragma comment(lib, "TwinkieX86.lib")
#endif
#include "imgui/imgui.h"
#include "minhook/include/MinHook.h"

using ModuleCreateFn = IModule * (*)(TwinkTrackmania*, ILoggert*);

extern TWINKIEX_API void AddModuleToQueue(ModuleCreateFn CreateModuleFn);