#pragma once

struct UObject {};
struct UClass {};
struct UConsole {};

struct UGameViewportClient
{
    char pad[0x38];
    UConsole* ViewportConsole;
};

struct UEngine
{
    char pad0[0xD0];
    UClass* ConsoleClass;
    char pad1[0x518];
    UGameViewportClient* GameViewport;
};
