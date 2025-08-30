#pragma once
#include <windows.h>
HHOOK g_hook;
extern "C" __declspec(dllexport) BOOL installhook();

extern "C" __declspec(dllexport) BOOL uninstallhook();

LRESULT CALLBACK KEYBOARDPROC(int ncode, WPARAM wParam, LPARAM Lparam);