#include "watch.hpp"

// core -> memory
#include "../memory/memory.hpp"

// core -> data
#include "../data.hpp"

// misc -> logger
#include "../../misc/logger/logger.hpp"

using namespace data;

namespace watch
{
	uptr decode_state( uptr address ) noexcept
	{
		u64 encoded = memory::read<u64>( address );
		u32 key = static_cast<u32>( address );
		u32 low = static_cast<u32>( encoded ) - key;
		u32 high = static_cast<u32>( encoded >> 32 ) - key;
		//
		return { ( static_cast<u64>( high ) << 32 ) | low };
	}

	u32 get_registry_flags( uptr state ) noexcept
	{
		if ( !state ) return {};
		//
		uptr global = memory::read<uptr>( state + offset::luau::state_to_global );
		if ( !global ) return {};
		//
		return { memory::read<u32>( global + offset::luau::registry_free ) };
	};

	uptr get_child( uptr instance, uptr child_offset ) noexcept
	{
		uptr list = memory::read<uptr>( instance + offset::instance::children_start );
		if ( !list ) return { invalid_state };
		//
		list = memory::read<uptr>( list );
		if ( !list ) return { invalid_state };
		//
		return { memory::read<uptr>( list + child_offset ) };
	};

	uptr get_script_context( uptr roblox_base ) noexcept
	{
		uptr fake_model = memory::read<uptr>( roblox_base + offset::instance::fake_data_model );
		if ( !fake_model ) return { invalid_state };
		//
		uptr data_model = memory::read<uptr>( fake_model + offset::instance::real_data_model );
		if ( !data_model ) return { invalid_state };
		//
		return { get_child( data_model, offset::instance::script_context ) };
	};

	u32 get_hyperion_violations( uptr hyperion_base ) noexcept
	{
		uptr violation_table = hyperion_base + offset::hyperion::violation_table;
		//
		u8 index = memory::read<u8>( violation_table + offset::hyperion::table_index );
		if ( index >= offset::hyperion::slot_count ) return {};
		uptr slot_address = violation_table + offset::hyperion::table_slots + ( index * offset::hyperion::slot_size );
		std::array<u8, offset::hyperion::slot_size> slot = memory::read<std::array<u8, offset::hyperion::slot_size>>( slot_address );
		//
		u32 violations = 0;
		for ( int i = 0; i < offset::hyperion::slot_size; ++i )
		{
			u8 value = static_cast<uint8_t>( ~slot[ i ] );
			value = static_cast<uint8_t>( ( value >> 2 ) | ( value << 6 ) );
			violations |= static_cast<uint32_t>( value ) << ( i * 8 );
		};
		//
		return { violations };
	};

	u32 get_luau_violations( uptr roblox_base ) noexcept
	{
		uptr script_context = get_script_context( roblox_base );
		if ( !script_context ) return { };
		//
		uptr encrypted_global_state = script_context + offset::luau::context_states + offset::luau::global_state_entry;
		uptr encrypted_actor_state = encrypted_global_state + offset::luau::actor_state_delta;
		//
		uptr global_state = decode_state( encrypted_global_state + offset::luau::encrypted_state_delta );
		uptr actor_state = decode_state( encrypted_actor_state + offset::luau::encrypted_state_delta );
		if ( !global_state || !actor_state ) return { };
		//
		u32 global_flags = get_registry_flags( global_state );
		u32 actor_flags = get_registry_flags( actor_state );
		u32 value = ( ( global_flags >> 28 ) & ( actor_flags >> 28 ) ) & 0x7;
		//
		return { value };
	};

	void log_violations( u32 luau_violations, u32 hyperion_violations ) noexcept
	{
		if ( hyperion_violations )
		{
			_WARN_LOG( "hyperion violation: 0x{:x}", hyperion_violations );
			for ( std::pair<const u32, const char*>& violation : data::known_hyperion_violations )
			{
				if ( hyperion_violations & violation.first )
				{
					_WARN_LOG( "hyperion: {}", violation.second );
				}
			}
		}
		else // nothing
		{
			// _INFO_LOG( "hyperion: 0x0" );
		}

		if ( luau_violations != 0x7 ) // 0x7 -> clean
		{
			_WARN_LOG( "luau violation: 0x{:x}", luau_violations );
			for ( std::pair<const u32, const char*>& violation : data::known_luau_violations )
			{
				if ( !( luau_violations & violation.first ) )
				{
					_WARN_LOG( "luau: {}", violation.second );
				}
			}
		}
		else // nothing
		{
			// _INFO_LOG( "luau: 0x7" );
		}
	};

} // namespace watch
