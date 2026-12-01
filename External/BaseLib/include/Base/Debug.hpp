#pragma once

#include "Types.hpp"
#include "String.hpp"

namespace base
{
	void BreakPoint();

	enum class MessageIcon : short
	{
		Warning = 0,
		Error,
		Info,
		Question
	};

	void ShowMessage(String message, String title, MessageIcon icon);

#ifdef _MSC_VER
	consteval int CurrentLine(int line = __builtin_LINE())
	{ 
		return line;
	}

	consteval const char* CurrentFile(const char* fileName = __builtin_FILE())
	{
		return fileName;
	}
#else
	consteval int CurrentLine(int line = 0)
	{
		return line;
	}

	consteval const char* CurrentFile(const char* fileName = "")
	{
		return fileName;
	}
#endif

	class Assert
	{
	public:
		static void IsTrue(bool equal, String message)
		{
			if (!equal)
			{
				ShowMessage(message, "Assetion failed\nLine: " + ToString(CurrentLine()), MessageIcon::Error);
				BreakPoint();
			}
		}

		
	};
}