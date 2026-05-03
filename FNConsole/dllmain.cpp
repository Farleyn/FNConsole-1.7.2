#define _CRT_SECURE_NO_WARNINGS

#include "structs.h"
#include <Windows.h>
#include <stdio.h>
#include <iostream>

static const uintptr_t GEngineOffset = 0x674AB20;
static const uintptr_t SCOIOffset    = 0x13DD730;

typedef UObject* (__fastcall* fStaticConstructObject_Internal)(
    UClass*   Class,
    UObject*  InOuter,
    void*     Name,
    int       SetFlags,
    unsigned int InternalSetFlags,
    UObject*  Template,
    bool      bCopyTransientsFromClassDefaults,
    void*     InstanceGraph,
    bool      bAssumeTemplateIsArchetype
);

DWORD WINAPI MainThread(LPVOID param)
{
    AllocConsole();
    freopen("CONOUT$", "w", stdout);

    std::cout << "FNConsole 1.7.2\n\n";

    uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandle(0));

    UEngine** pGEngine = reinterpret_cast<UEngine**>(base + GEngineOffset);
    UEngine*  GEngine  = nullptr;

    while (!(GEngine = *pGEngine))
        Sleep(100);

    while (!GEngine->GameViewport)
        Sleep(100);

    fStaticConstructObject_Internal SCOI =
        reinterpret_cast<fStaticConstructObject_Internal>(base + SCOIOffset);

    UConsole* Console = reinterpret_cast<UConsole*>(
        SCOI(GEngine->ConsoleClass,
             reinterpret_cast<UObject*>(GEngine->GameViewport),
             nullptr, 0, 0, nullptr, false, nullptr, false)
    );

    GEngine->GameViewport->ViewportConsole = Console;

    std::cout << "Console enabled. Press ~ in-game.\n";

    FreeLibraryAndExitThread(reinterpret_cast<HMODULE>(param), 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved)
{
    if (dwReason == DLL_PROCESS_ATTACH)
        CreateThread(0, 0, MainThread, hModule, 0, 0);
    return TRUE;
}
