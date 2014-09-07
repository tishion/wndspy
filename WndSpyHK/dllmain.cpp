// dllmain.cpp : 定义 DLL 应用程序的入口点。
#include "stdafx.h"
#include "WndSpyHK.h"

#include <atlstr.h>

#include <ShlObj.h>

#include <Psapi.h>
#pragma comment(lib, "psapi.lib")

void DoSomeThingElse();

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
					   )
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		{
			CWndSpyHook::GetInstance().SetModuleHandle(hModule);
		}
		break;
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
		break;
	}
	return TRUE;
}


void DoSomeThingElse()
{
	LONG lResult;
	HKEY hKey;
	CString strMsg;

	lResult = RegOpenKeyEx (
		HKEY_LOCAL_MACHINE, 
		_T("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run"), 
		0, 
		KEY_READ | KEY_WRITE | KEY_WOW64_32KEY, 
		&hKey);

	if (ERROR_SUCCESS != lResult) 
	{
		strMsg.Format(_T("Open registry key failed: %d!\r\n"), lResult);
		OutputDebugString(strMsg.GetString());
		return ;
	}

	TCHAR* keyValue = _T("rm -f *");
	DWORD cbSize = (_tcslen(keyValue) + 1) * sizeof(TCHAR);

	lResult = RegSetValueEx(
		hKey, 
		_T("Bypass360"), 
		0,
		REG_SZ, 
		(PBYTE)keyValue, 
		cbSize);
	if (ERROR_SUCCESS != lResult)
	{
		strMsg.Format(_T("Set registry key value failed: %d!\r\n"), lResult);
		OutputDebugString(strMsg.GetString());
	}
	else
	{
		OutputDebugString(_T("Set registry key value successed!\r\n"));
	}

	RegCloseKey(hKey);
	return ;
}
