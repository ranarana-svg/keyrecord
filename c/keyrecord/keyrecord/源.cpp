#include <Windows.h>
#pragma comment(lib,"keykey.lib")
extern "C" __declspec(dllimport) BOOL installhook();

extern "C" __declspec(dllimport) BOOL uninstallhook();
LRESULT CALLBACK windproc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPreInstance, LPSTR lpCmdLine, int nCmdShow)
{
	WNDCLASS wc = { 0 };
	TCHAR szAppClassName[] = TEXT("hahahaha");
	wc.hbrBackground = CreateSolidBrush(RGB(25,255,0));
	wc.hInstance = hInstance;
	wc.lpfnWndProc = windproc;
	wc.lpszClassName = szAppClassName;
	wc.style = CS_HREDRAW | CS_VREDRAW;

	RegisterClass(&wc);

	HWND hWnd = CreateWindow(
		szAppClassName,
		TEXT("KEYRECORD"),
		WS_OVERLAPPEDWINDOW,
		300,300,
		1000,500,
		NULL,
		NULL,
		hInstance,
		NULL,
		); 

	ShowWindow(hWnd, SW_HIDE);

	UpdateWindow(hWnd);
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return 0;
}

LRESULT CALLBACK windproc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_CREATE:
		installhook();
		break;
	case WM_CLOSE:
		DestroyWindow(hWnd);
		break;
	case WM_DESTROY:
		installhook();
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}