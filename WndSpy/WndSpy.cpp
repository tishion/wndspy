// WndSpy.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"
#include <Windows.h>
#include <tchar.h>
#include <conio.h>
#include <locale.h>
#include "../WndSpyHK/WndSpyHK.h"

#ifdef _WIN64
#ifdef _DEBUG
#pragma comment (lib, "../x64/Debug/WndSpyHK.lib")
#else
#pragma comment (lib, "../x64/Release/WndSpyHK.lib")
#endif
#else
#ifdef _DEBUG
#pragma comment (lib, "../Debug/WndSpyHK.lib")
#else
#pragma comment (lib, "../Release/WndSpyHK.lib")
#endif
#endif




int _tmain(int argc, _TCHAR* argv[])
{
	_tsetlocale(LC_ALL, _T("chs"));

	_tprintf(_T("按任意键设置钩子……\r\n"));
	_getch();

	if (FALSE == CWndSpyHook::GetInstance().SetHook())
	{
		_tprintf(_T("设置钩子失败!\r\n"));
	}
	else
	{
		_tprintf(_T("已经设置钩子，请用DbgView查看输出!\r\n"));
	}

	_tprintf(_T("按任意键移除钩子并退出程序……\r\n"));
	_getch();

	CWndSpyHook::GetInstance().RemoveHook();

	return 0;
}

