#pragma once
class JGWindow
{
private:
	int			m_px;
	int			m_py;
	int			m_width;
	int			m_height;
	HWND		m_hwnd;
	HINSTANCE	m_hinstance;
	WNDPROC		m_proc;

	wchar_t		m_className [30] = L"";
	wchar_t		m_wndName [30] = L"";

public:
	JGWindow(int x, int y, int width, int height, HINSTANCE hinstance, WNDPROC proc, const wchar_t* className, const wchar_t* wndName);
	~JGWindow();

	bool	Init();
	int		Run();
	LRESULT MessageProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
};

