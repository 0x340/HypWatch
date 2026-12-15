#pragma once

#include "../../misc/common.hpp"

namespace watch
{
	constexpr uptr invalid_state{ 0 };
	uptr decrypt_state( uptr encrypted_state ) noexcept;
	//
	i32 get_registry( uptr state, i32 bit_index ) noexcept;
	uptr get_script_context( uptr roblox_base ) noexcept;
	//
	u32 get_hyperion_violations( uptr hyperion_base ) noexcept;
	u32 get_luau_violations( uptr roblox_base ) noexcept;
	//
	void log_violations( u32 luau_violations, u32 hyperion_violations ) noexcept;
} // namespace watch
