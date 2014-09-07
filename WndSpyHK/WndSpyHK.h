// 下列 ifdef 块是创建使从 DLL 导出更简单的
// 宏的标准方法。此 DLL 中的所有文件都是用命令行上定义的 WNDSPYHK_EXPORTS
// 符号编译的。在使用此 DLL 的
// 任何其他项目上不应定义此符号。这样，源文件中包含此文件的任何其他项目都会将
// WNDSPYHK_API 函数视为是从 DLL 导入的，而此 DLL 则将用此宏定义的
// 符号视为是被导出的。
#ifdef WNDSPYHK_EXPORTS
#define WNDSPYHK_API __declspec(dllexport)
#else
#define WNDSPYHK_API __declspec(dllimport)
#endif

class WNDSPYHK_API CWndSpyHook
{
public:
	static CWndSpyHook& GetInstance();

protected:
	CWndSpyHook();
	~CWndSpyHook();

public:
	void SetModuleHandle(HMODULE h);
	BOOL SetHook();
	BOOL RemoveHook();

private:
	HMODULE m_hMod;
};

//// 此类是从 WndSpyHK.dll 导出的
//class WNDSPYHK_API CWndSpyHK {
//public:
//	CWndSpyHK(void);
//	// TODO: 在此添加您的方法。
//};
//
//extern WNDSPYHK_API int nWndSpyHK;
//
//WNDSPYHK_API int fnWndSpyHK(void);
