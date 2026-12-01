#include "Debug.hpp"

#ifdef WINDOWS
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif // WINDOWS

namespace base
{
	void BreakPoint()
	{
#ifdef _MSC_VER
		__debugbreak();
#endif // _MSC_VER
	}

#ifdef WINDOWS
	inline uint MessageIconToWin(MessageIcon icon)
	{
		switch (icon)
		{
		case MessageIcon::Warning:
			return MB_ICONWARNING;
		case MessageIcon::Error:
			return MB_ICONERROR;
		case MessageIcon::Info:
			return MB_ICONINFORMATION;
		case MessageIcon::Question:
			return MB_ICONQUESTION;
		default:
			return 0;
		}
	}
#endif // WINDOWS

	void ShowMessage(String message, String title, MessageIcon icon)
	{
#ifdef WINDOWS
		MessageBoxA(nullptr, message.Pointer(), title.Pointer(), MB_OK | MessageIconToWin(icon));
#endif // WINDOWS
	}
}