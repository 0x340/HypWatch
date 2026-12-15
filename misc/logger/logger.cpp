// core -> misc
#include "logger.hpp"

#include <io.h>
#include <fcntl.h>

namespace logger
{
	constexpr std::array<std::pair<const char*, u32>, 4> levels =
	{
		std::pair{ "dbg", 0x6082b6u },
		std::pair{ "info", 0x60b67au },
		std::pair{ "warn", 0xb6a860u },
		std::pair{ "error", 0xb66060u }
	};

	c_logger::c_logger( ) noexcept
	{
		::FreeConsole( );
		//
		const HANDLE original_stdout = ::GetStdHandle( STD_OUTPUT_HANDLE );
		HANDLE console_output = INVALID_HANDLE_VALUE;
		//
		if ( ::AllocConsole( ) )
		{
			::SetConsoleOutputCP( CP_UTF8 );
			::SetConsoleCP( CP_UTF8 );
			//
			console_output = ::CreateFileA( "CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
										   OPEN_EXISTING, 0, nullptr );
			//
			::SetStdHandle( STD_OUTPUT_HANDLE, original_stdout );
			//
			if ( console_output != INVALID_HANDLE_VALUE )
			{
				const i32 descriptor = ::_open_osfhandle( iptr( console_output ), _O_TEXT );
				//
				if ( descriptor != -1 )
				{
					m_file = ::_fdopen( descriptor, "w" );
					//
					if ( m_file )
					{
						std::setvbuf( m_file, nullptr, _IOFBF, 4096 );
					}
				}
			}
		}
		//
		::SetConsoleTitleA( "version 219ebb0408944973" );
		//
		if ( console_output != INVALID_HANDLE_VALUE )
		{
			CONSOLE_FONT_INFOEX font_information{};
			font_information.cbSize = sizeof( font_information );
			font_information.dwFontSize = { 0, 14 };
			font_information.FontFamily = FF_DONTCARE;
			font_information.FontWeight = FW_NORMAL;
			::wcscpy_s( font_information.FaceName, L"MS Gothic" );
			::SetCurrentConsoleFontEx( console_output, FALSE, &font_information );
			//
			SMALL_RECT bounds{ 0, 0, 80, 20 };
			::SetConsoleWindowInfo( console_output, TRUE, &bounds );
			//
			DWORD console_mode = 0;
			//
			if ( ::GetConsoleMode( console_output, &console_mode ) )
			{
				console_mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
				::SetConsoleMode( console_output, console_mode );
			}
		}
		//
		const HWND console_window = ::GetConsoleWindow( );
		::SetWindowPos( console_window, HWND_TOPMOST, 0, 0, 0, 0, SWP_DRAWFRAME | SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW );
	}

	c_logger::~c_logger( )
	{
		const std::lock_guard<std::mutex> lock( m_mutex );
		//
		if ( m_file )
		{
			std::fflush( m_file );
			std::fclose( m_file );
			m_file = nullptr;
		}
	}

	std::pair<const char*, u32> c_logger::get_level_info( e_log_level level ) noexcept
	{
		return { levels[ usize( level ) ] };
	}
} // namespace logger
