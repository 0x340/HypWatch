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
	uptr decrypt_state( uptr encrypted_state ) noexcept
	{
		u32 low = memory::read<u32>( encrypted_state ) -  static_cast<uint32_t>( encrypted_state );
		u32 high = memory::read<u32>( encrypted_state + 4 ) -  static_cast<uint32_t>( encrypted_state );
		//
		u64 value = static_cast<u64>( high ) << 32;
		value |= low;
		//
		return { value };
	}

	i32 get_registry( uptr state, i32 bit_index ) noexcept
	{
		if ( !state ) return {};
		//
		uptr global = memory::read<uptr>( state + offset::luau::state_to_global );
		if ( !global ) return {};
		//
		u32 registry = memory::read<u32>( global + offset::luau::registry_free );
		if ( !registry ) return {};
		//
		i32 value = ( registry >> bit_index ) & 1;
		//
		return { value };
	};

	uptr get_script_context( uptr roblox_base ) noexcept
	{
		uptr data_model = memory::read<uptr>( roblox_base + offset::instance::fake_data_model );
		if ( !data_model ) return { invalid_state };
		//
		data_model = memory::read<uptr>( data_model + offset::instance::real_data_model );
		//
		uptr children = memory::read<uptr>( data_model + offset::instance::children_start );
		if ( !children ) return { invalid_state };
		//
		children = memory::read<uptr>( children );
		uptr context = memory::read<uptr>( children + offset::instance::script_context );
		if ( !context ) return { invalid_state };
		//
		return { context };
	};

	u32 get_hyperion_violations( uptr hyperion_base ) noexcept
	{
		uptr violation_table = hyperion_base + offset::hyperion::violation_table;
		//
		u8 index = memory::read<u8>( violation_table + offset::hyperion::table_index );
		if ( index >= offset::hyperion::slot_count ) return {};
		uptr encrypted_tabe = violation_table + ( index * offset::hyperion::slot_size ) + offset::hyperion::table_slots;
		//
		u32 violations = 0;
		for (int i = 0; i < offset::hyperion::slot_size; ++i)
		{
			u8 value = memory::read<u8>( encrypted_tabe + i );
			//
			value = static_cast<uint8_t>( ~value );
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
		uptr global_state = decrypt_state( encrypted_global_state + offset::luau::encrypted_state_delta );
		uptr actor_state = decrypt_state( encrypted_actor_state + offset::luau::encrypted_state_delta );
		if ( !global_state || !actor_state ) return { };
		//
		u32 value = u32(
			( get_registry( global_state, 28 ) & get_registry( actor_state, 28 ) ) |
			( ( get_registry( global_state, 29 ) & get_registry( actor_state, 29 ) ) << 1 ) |
			( ( get_registry( global_state, 30 ) & get_registry( actor_state, 30 ) ) << 2 ) );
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
		else
		{
			// _INFO_LOG( "hyperion: 0x0" );
		}

		if ( luau_violations != 0x7 ) // 0x7 is clean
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
		else
		{
			// _INFO_LOG( "luau: 0x7" );
		}
	};

} // namespace watch
