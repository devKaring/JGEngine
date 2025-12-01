#include "pch.h"
#include "JGWindow.h"

JGWindow::JGWindow(int x, int y, int width, int height, HINSTANCE hinstance, WNDPROC proc, const wchar_t* className, const wchar_t* wndName)
	: m_px(x), m_py(y), m_width(width), m_height(height), m_hinstance(hinstance), m_proc(proc)
{
	::memcpy(m_className, className, wcslen(className) * sizeof(wchar_t));
	::memcpy(m_wndName, wndName, wcslen(wndName) * sizeof(wchar_t));
}

JGWindow::~JGWindow()
{
}

bool JGWindow::Init()
{
	WNDCLASSEX wc = { 0 };
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = m_proc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = m_hinstance;
	wc.hIcon = LoadIcon(m_hinstance, IDI_APPLICATION);
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.lpszMenuName = NULL;
	wc.lpszClassName = m_className;
	wc.hIconSm = LoadIcon(wc.hInstance, IDI_APPLICATION);

	if (!RegisterClassEx(&wc))
	{
		MessageBox(NULL,
			(L"Call to RegisterClassEx failed!"),
			(L"Windows Desktop Guided Tour"),
			NULL);

		return false;
	}

	m_hwnd = CreateWindow(
		m_className,
		m_wndName,
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		m_width, m_height,
		NULL,
		NULL,
		m_hinstance,
		this);

	if (!m_hwnd)
	{
		MessageBox(NULL,
			(L"Call to CreateWindow failed!"),
			(L"Windows Desktop Guided Tour"),
			NULL);

		return false;
	}

	ShowWindow(m_hwnd, 10);
	UpdateWindow(m_hwnd);

	return true;
}

int JGWindow::Run()
{
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return (int)msg.wParam;
}

LRESULT JGWindow::MessageProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	{
		PAINTSTRUCT ps;
		HDC hdc;

		switch (message)
		{
		case WM_CREATE:
			break;

		case WM_PAINT:
		{
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);

			
			EndPaint(hwnd, &ps);
			break;
		}

		case WM_DESTROY:
			PostQuitMessage(0);
			break;
		default:
			return DefWindowProc(hwnd, message, wParam, lParam);
			break;
		}
	}
}