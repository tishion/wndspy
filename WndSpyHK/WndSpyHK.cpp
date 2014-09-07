// WndSpyHK.cpp : 定义 DLL 应用程序的导出函数。
//

#include "stdafx.h"
#include <atlstr.h>
#include "WndSpyHK.h"

#pragma data_seg(".shared")
HHOOK g_hHook = NULL;
#pragma data_seg()
#pragma comment(linker, "/SECTION:.shared,RWS")

LRESULT CALLBACK CBTHoolProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	if (nCode < HC_ACTION)
	{
		return CallNextHookEx(g_hHook, nCode, wParam, lParam);
	}

	if (nCode == HCBT_CREATEWND)
	{
		HWND hWnd = (HWND)wParam;

		CString strWndClassName;
		GetClassName(hWnd, strWndClassName.GetBuffer(MAX_PATH), MAX_PATH);
		strWndClassName.ReleaseBuffer();

		DWORD dwPid = GetCurrentProcessId();
		DWORD dwTid = GetCurrentThreadId();

		CString strImageFile;
		GetModuleFileName(NULL, strImageFile.GetBuffer(MAX_PATH), MAX_PATH);
		strImageFile.ReleaseBuffer();

		CString strCmdLine = GetCommandLine();

		CString str;
		str.Format(
			_T("\t\t++++++++++++++\r\n")
			_T("\t\t|WndClassName: %s\r\n")
			_T("\t\t|         Pid: %d\r\n")
			_T("\t\t|         Tid: %d\r\n")
			_T("\t\t|   ImageFile: %s\r\n")
			_T("\t\t|     CmdLine: %s"), 
			strWndClassName.GetString(), 
			dwPid, dwTid, 
			strImageFile.GetString(),
			strCmdLine.GetString());

		OutputDebugString(str.GetString());
	}

	return CallNextHookEx(g_hHook, nCode, wParam, lParam);
}

//// 这是导出变量的一个示例
//WNDSPYHK_API int nWndSpyHK=0;
//
//// 这是导出函数的一个示例。
//WNDSPYHK_API int fnWndSpyHK(void)
//{
//	return 42;
//}
//
//// 这是已导出类的构造函数。
//// 有关类定义的信息，请参阅 WndSpyHK.h
//CWndSpyHK::CWndSpyHK()
//{
//	return;
//}

CWndSpyHook& CWndSpyHook::GetInstance()
{
	static CWndSpyHook s_Instance;
	return s_Instance;
}

CWndSpyHook::CWndSpyHook()
{
	m_hMod = NULL;
}

CWndSpyHook::~CWndSpyHook()
{
	m_hMod = NULL;
}


void CWndSpyHook::SetModuleHandle(HMODULE h)
{
	if (h)
	{
		m_hMod = h;
	}
}

BOOL CWndSpyHook::SetHook()
{
	g_hHook = ::SetWindowsHookEx(WH_CBT, CBTHoolProc, m_hMod, 0);
	return (g_hHook != NULL);
}

BOOL CWndSpyHook::RemoveHook()
{
	return ::UnhookWindowsHookEx(g_hHook);
}