#pragma once

// core -> misc
#include "../common.hpp"

#define _DBG_LOG( ... ) do { if ( logger::g_logger ) { logger::g_logger->log( logger::e_log_level::log_level_debug, __VA_ARGS__ ); } } while ( 0 )
#define _INFO_LOG( ... ) do { if ( logger::g_logger ) { logger::g_logger->log( logger::e_log_level::log_level_info, __VA_ARGS__ ); } } while ( 0 )
#define _WARN_LOG( ... ) do { if ( logger::g_logger ) { logger::g_logger->log( logger::e_log_level::log_level_warning, __VA_ARGS__ ); } } while ( 0 )
#define _ERR_LOG( ... ) do { if ( logger::g_logger ) { logger::g_logger->log( logger::e_log_level::log_level_error, __VA_ARGS__ ); } } while ( 0 )

namespace logger
{
	enum class e_log_level : u8
	{
		log_level_debug,
		log_level_info,
		log_level_warning,
		log_level_error
	}; // enum class e_log_level

	class c_logger
	{
		mutable std::mutex m_mutex;
		FILE* m_file = nullptr;

		[[nodiscard]] static std::pair<const char*, u32> get_level_info( e_log_level level ) noexcept;
		[[nodiscard]] static HANDLE initialize_console( ) noexcept;
		static void resize_console( HANDLE console_output ) noexcept;
		static void configure_console( HANDLE console_output ) noexcept;

	public:
		c_logger( ) noexcept;
		~c_logger( );

		c_logger( const c_logger& ) = delete;
		c_logger& operator=( const c_logger& ) = delete;

		template <typename... arguments_t>
		void log( e_log_level level, std::format_string<arguments_t...> format, arguments_t&&... arguments ) noexcept
		{
			if ( !m_file )
			{
				return;
			}
			//
			const std::string message = std::format( format, std::forward<arguments_t>( arguments )... );
			const std::pair<const char*, u32> level_info = get_level_info( level );
			//
			const char* level_string = level_info.first;
			const u32 color = level_info.second;
			//
			const u8 red = u8( ( color >> 16 ) & 0xff );
			const u8 green = u8( ( color >> 8 ) & 0xff );
			const u8 blue = u8( color & 0xff );
			//
			const std::chrono::time_point<std::chrono::system_clock> now = std::chrono::system_clock::now( );
			//
			const std::string coloured = std::format(
				"[{:%H:%M:%S}] [\x1b[38;2;{};{};{}m{}\x1b[0m] {}\n", std::chrono::floor<std::chrono::seconds>( now ), red, green, blue,
				level_string, message );
			//
			const std::lock_guard<std::mutex> lock( m_mutex );
			//
			if ( m_file )
			{
				std::fputs( coloured.c_str( ), m_file );
				std::fflush( m_file );
			}
		}
	}; // class c_logger

	inline std::unique_ptr<c_logger> g_logger;
} // namespace logger
