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

	HANDLE c_logger::initialize_console( ) noexcept
	{
		::FreeConsole( );
		//
		if ( !::AllocConsole( ) )
		{
			return { INVALID_HANDLE_VALUE };
		}
		//
		::SetConsoleOutputCP( CP_UTF8 );
		::SetConsoleCP( CP_UTF8 );
		//
		return { ::CreateFileA( "CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
							   OPEN_EXISTING, 0, nullptr ) };
	}

	void c_logger::resize_console( HANDLE console_output ) noexcept
	{
		CONSOLE_SCREEN_BUFFER_INFO buffer_information{};
		//
		if ( ::GetConsoleScreenBufferInfo( console_output, &buffer_information ) )
		{
			const SHORT width = (std::max)( buffer_information.dwSize.X, SHORT{ 80 } );
			const SHORT height = (std::max)( buffer_information.dwSize.Y, SHORT{ 20 } );
			//
			if ( width != buffer_information.dwSize.X or height != buffer_information.dwSize.Y )
			{
				::SetConsoleScreenBufferSize( console_output, COORD{ width, height } );
			}
		}
		//
		SMALL_RECT bounds{ 0, 0, 79, 19 };
		::SetConsoleWindowInfo( console_output, TRUE, &bounds );
	}

	void c_logger::configure_console( HANDLE console_output ) noexcept
	{
		::SetConsoleTitleA( "version c1f9d027352b4852" );
		//
		CONSOLE_FONT_INFOEX font_information{};
		font_information.cbSize = sizeof( font_information );
		font_information.dwFontSize = { 0, 14 };
		font_information.FontFamily = FF_DONTCARE;
		font_information.FontWeight = FW_NORMAL;
		::wcscpy_s( font_information.FaceName, L"MS Gothic" );
		::SetCurrentConsoleFontEx( console_output, FALSE, &font_information );
		//
		resize_console( console_output );
		//
		DWORD console_mode = 0;
		//
		if ( ::GetConsoleMode( console_output, &console_mode ) )
		{
			console_mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
			::SetConsoleMode( console_output, console_mode );
		}
		//
		const HWND console_window = ::GetConsoleWindow( );
		//
		if ( console_window )
		{
			::SetWindowPos( console_window, HWND_TOPMOST, 0, 0, 0, 0, SWP_DRAWFRAME | SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW );
		}
	}

	c_logger::c_logger( ) noexcept
	{
		const HANDLE console_output = initialize_console( );
		//
		if ( console_output == INVALID_HANDLE_VALUE )
		{
			return;
		}
		//
		configure_console( console_output );
		//
		const i32 descriptor = ::_open_osfhandle( iptr( console_output ), _O_TEXT );
		//
		if ( descriptor == -1 )
		{
			::CloseHandle( console_output );
			return;
		}
		//
		m_file = ::_fdopen( descriptor, "w" );
		//
		if ( !m_file )
		{
			::_close( descriptor );
			return;
		}
		//
		std::setvbuf( m_file, nullptr, _IOFBF, 4096 );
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
