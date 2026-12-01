#include "Console.hpp"

#ifdef WINDOWS
#include <Windows.h>

#endif // WINDOWS

namespace base
{
	class IConsoleWriter
	{
	public:
		virtual void Write(char* data, usize length);

		virtual ~IConsoleWriter() = default;
	};

	IConsoleWriter* writer;

	void IConsoleWriter::Write(char* data, usize length)
	{

	}

#ifdef WINDOWS
	class Win32ConsoleWriter : public IConsoleWriter
	{
	private:
		void* consoleHandle;
	public:
		Win32ConsoleWriter()
		{
			consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
		}

		void Write(char* data, usize length) override
		{
			WriteConsoleA(consoleHandle, data, static_cast<int>(sizeof(char) * length), nullptr, nullptr);
		}

		~Win32ConsoleWriter()
		{
			FreeConsole();
		}
	};
#endif

	class Initializator
	{
	public:
		Initializator()
		{
#ifdef WINDOWS
			writer = new Win32ConsoleWriter();
#else
			writer = new IConsoleWriter();
#endif
		}

		~Initializator()
		{
			delete writer;
		}
	};

	Initializator init;

	/*
	*
	*/

	void Print(String& value)
	{
		writer->Write(value.Pointer(), value.Length());
	}

	void Println(String& value)
	{
		String str = value + "\n";

		writer->Write(str.Pointer(), str.Length());
	}
}