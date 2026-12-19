#pragma once

// misc
#include "../misc/common.hpp"

namespace data
{
	static std::map<u32, const char*> known_hyperion_violations
	{
		{ 0x001, "Hardware Integrity Failure" },
		{ 0x002, "In Virtual Machine" },
		{ 0x008, "Unauthorized Memory Image Check" },
		{ 0x010, "Hidden Module Check" },
		{ 0x020, "RX Page Outside Trusted Image" },
		{ 0x040, "Untrusted Third-Party Software" },
		{ 0x200, "Exception from Untrusted Source" },
		{ 0x400, "Warbird Abuse" },
		{ 0x800, "Image Integrity Failure" },
	}; // map known_hyperion_violations

	static std::map<u32, const char*> known_luau_violations
	{
		{ 0x1, "VM Operand" },
		{ 0x2, "GC Object" },
		{ 0x4, "Bytecode Signature" },
	}; // map known_luau_violations

	namespace offset
	{
		namespace hyperion
		{
			constexpr uptr violation_table{ 0x5ec98 }; // table @ RobloxPlayerBeta.dll -> ViolationTable
			constexpr uptr table_index{ 0x10 };	// u8 @ ViolationTable -> Index
			constexpr uptr table_slots{ 0x18 };	// u8[ 7 * 4 ] @ ViolationTable -> Slots
			constexpr uptr table_xor_key{ 0x39 };	// u8[ 4 ] @ ViolationTable -> XorKey
			//
			constexpr int slot_count{ 7 };	// i32 @ ViolationTable -> SlotCount
			constexpr int slot_size{ 4 };	// i32 @ ViolationTable -> SlotSize
			//
			constexpr uptr table_read_size{ table_xor_key + slot_size }; // u8[ 0x3d ] @ ViolationTable -> ReadSize
		} // namespace hyperion

		namespace instance
		{
			constexpr uptr fake_data_model{ 0x940d350 }; // u64 @ RobloxPlayerBeta.exe -> FakeDataModel::Pointer
			constexpr uptr real_data_model{ 0x1f8 };		// u64 @ FakeDataModel -> RealDataModel
			constexpr uptr children_start{ 0x70 };		// u64 @ Instance -> ChildrenStart
			constexpr uptr script_context{ 0x450 };		// u64 @ DataModel -> ScriptContext
		} // namespace instance

		namespace luau
		{
			constexpr uptr state_to_global{ 0x20 };	// u64 @ LuaState -> Global
			constexpr uptr registry_free{ 0x630 };	// u32 @ GlobalState -> RegistryFree
			//
			constexpr uptr context_states{ 0x118 };		// u64 @ ScriptContext -> GlobalStates
			constexpr uptr global_state_entry{ 0x110 };	// u64 @ GlobalStates -> GlobalState
			constexpr uptr actor_state_delta{ 0x320 };	// u64 @ GlobalState -> ActorState
			constexpr uptr encrypted_state_delta{ 0x210 }; // u64 @ GlobalState -> EncryptedState
		} // namespace luau

	} // namespace offset

} // namespace data
