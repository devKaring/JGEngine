#include <windows.h>
#include <iostream>
#include "CorePch.h"
#include "JGWindow.h"
// 윈도우 프로시저 (이벤트 처리기)
static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    JGWindow* wnd = nullptr;

	if (message == WM_NCCREATE)
	{
		LPCREATESTRUCT pCS = (LPCREATESTRUCT)lParam;
		SetLastError(0);
		wnd = reinterpret_cast<JGWindow*>(pCS->lpCreateParams);

		if (!SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)wnd))
		{
			if (GetLastError() != 0) return E_FAIL;
		}
	}
	else
	{
		wnd = reinterpret_cast<JGWindow*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
	}

	if (wnd)
		return wnd->MessageProc(hWnd, message, wParam, lParam);

	return DefWindowProc(hWnd, message, wParam, lParam);
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrev, LPSTR lpCmdLine, int nCmdShow)
{
    JGWindow jgWindow(0, 0, 800, 600, hInstance, WndProc, L"JGSpriteTool", L"스프라이트 툴");
    if (jgWindow.Init())
        jgWindow.Run();

}
