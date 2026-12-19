// misc
#include "misc/common.hpp"
#include "misc/logger/logger.hpp"

// core -> memory
#include "core/memory/memory.hpp"

// core -> watch
#include "core/watch/watch.hpp"

i32 main( ) // version c1f9d027352b4852
{
	logger::g_logger = std::make_unique<logger::c_logger>( );
	//
	if ( !memory::open_process("RobloxPlayerBeta.exe" ) )
	{
		_ERR_LOG( "failed to open process" );
		return { 1 };
	}
	//
	uptr hyperion_base = memory::get_module( "RobloxPlayerBeta.dll" );
	uptr roblox_base = memory::get_base_address( );
	//
	_DBG_LOG( "roblox base: {:#x}", roblox_base );
	_DBG_LOG( "hyperion base: {:#x}", hyperion_base );
	//
	while ( true )
	{
		u32 hyperion_violations = watch::get_hyperion_violations( hyperion_base );
		u32 luau_violations = watch::get_luau_violations( roblox_base );
		//
		watch::log_violations( luau_violations, hyperion_violations );
		//
		Sleep( 250 );
	}
	//
	return { 0 };
};
