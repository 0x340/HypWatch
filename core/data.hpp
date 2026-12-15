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
		namespace hyperion // outdated
		{
			constexpr u64 violation_table{ 0x52cee }; // table @ RobloxPlayerBeta.dll -> ViolationTable
			constexpr u64 table_index{ 0x7 };	// u8 @ ViolationTable -> Index
			constexpr u64 table_slots{ 0xb };	// u8[4] @ ViolationTable -> Slots[ index ]
			//
			constexpr int slot_count{ 7 };	// i32 @ ViolationTable -> SlotCount
			constexpr int slot_size{ 4 };	// i32 @ ViolationTable -> SlotSize
		} // namespace hyperion

		namespace instance
		{
			constexpr u64 fake_data_model{ 0x9c93ef8 }; // u64 @ RobloxPlayerBeta.exe -> FakeDataModel::Pointer
			constexpr u64 real_data_model{ 0x1f8 };		// u64 @ FakeDataModel -> RealDataModel
			constexpr u64 children_start{ 0x70 };		// u64 @ Instance -> ChildrenStart
			constexpr u64 script_context{ 0x440 };		// u64 @ DataModel -> ScriptContext
		} // namespace instance

		namespace luau
		{
			constexpr u64 state_to_global{ 0x20 };	// u64 @ LuaState -> Global
			constexpr u64 registry_free{ 0x630 };	// u32 @ GlobalState -> RegistryFree
			//
			constexpr u64 context_states{ 0x118 };		// u64 @ ScriptContext -> GlobalStates
			constexpr u64 global_state_entry{ 0x110 };	// u64 @ GlobalStates -> GlobalState
			constexpr u64 actor_state_delta{ 0x320 };	// u64 @ GlobalState -> ActorState
			constexpr u64 encrypted_state_delta{ 0x210 }; // u64 @ GlobalState -> EncryptedState
		} // namespace luau

	} // namespace offset

} // namespace data
