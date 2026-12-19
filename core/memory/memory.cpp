
// core -> memory
#include "memory.hpp"

namespace memory
{
    namespace helper
    {
        HANDLE proc_handle = nullptr;
        nt_read_fn read_syscall = nullptr;
        nt_write_fn write_syscall = nullptr;
        NTSTATUS(WINAPI* open_process_syscall)(PHANDLE, ACCESS_MASK, PVOID, PVOID) = nullptr;
        NTSTATUS(WINAPI* close_syscall)(HANDLE) = nullptr;
        NTSTATUS(WINAPI* allocate_virtual_syscall)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG) = nullptr;
        NTSTATUS(WINAPI* protect_virtual_syscall)(HANDLE, PVOID*, PSIZE_T, ULONG, PULONG) = nullptr;
        NTSTATUS(WINAPI* query_virtual_syscall)(HANDLE, PVOID, ULONG, PVOID, SIZE_T, PSIZE_T) = nullptr;
        NTSTATUS(WINAPI* query_info_process_syscall)(HANDLE, ULONG, PVOID, ULONG, PULONG) = nullptr;
        NTSTATUS(WINAPI* query_system_info_syscall)(ULONG, PVOID, ULONG, PULONG) = nullptr;

        nt_read_fn build_read_syscall () noexcept
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x3F, 0x00, 0x00, 0x00, /* NtReadVirtualMemory */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<nt_read_fn>(exec)};
        }

        nt_write_fn build_write_syscall () noexcept
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x3A, 0x00, 0x00, 0x00, /* NtWriteVirtualMemory */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<nt_write_fn>(exec)};
        }

        NTSTATUS(WINAPI* build_open_process_syscall () noexcept)(PHANDLE, ACCESS_MASK, PVOID, PVOID)
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x26, 0x00, 0x00, 0x00, /* NtOpenProcess */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<NTSTATUS(WINAPI*)(PHANDLE, ACCESS_MASK, PVOID, PVOID)>(exec)};
        }

        NTSTATUS(WINAPI* build_close_syscall () noexcept)(HANDLE)
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x0F, 0x00, 0x00, 0x00, /* NtClose */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<NTSTATUS(WINAPI*)(HANDLE)>(exec)};
        }

        NTSTATUS(WINAPI* build_allocate_virtual_syscall () noexcept)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG)
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x18, 0x00, 0x00, 0x00, /* NtAllocateVirtualMemory */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<NTSTATUS(WINAPI*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG)>(exec)};
        }

        NTSTATUS(WINAPI* build_protect_virtual_syscall () noexcept)(HANDLE, PVOID*, PSIZE_T, ULONG, PULONG)
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x50, 0x00, 0x00, 0x00, /* NtProtectVirtualMemory */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<NTSTATUS(WINAPI*)(HANDLE, PVOID*, PSIZE_T, ULONG, PULONG)>(exec)};
        }

        NTSTATUS(WINAPI* build_query_virtual_syscall () noexcept)(HANDLE, PVOID, ULONG, PVOID, SIZE_T, PSIZE_T)
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x23, 0x00, 0x00, 0x00, /* NtQueryVirtualMemory */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<NTSTATUS(WINAPI*)(HANDLE, PVOID, ULONG, PVOID, SIZE_T, PSIZE_T)>(exec)};
        }

        NTSTATUS(WINAPI* build_query_info_process_syscall () noexcept)(HANDLE, ULONG, PVOID, ULONG, PULONG)
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x19, 0x00, 0x00, 0x00, /* NtQueryInformationProcess */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<NTSTATUS(WINAPI*)(HANDLE, ULONG, PVOID, ULONG, PULONG)>(exec)};
        }

        NTSTATUS(WINAPI* build_query_system_info_syscall () noexcept)(ULONG, PVOID, ULONG, PULONG)
        {
            static constexpr std::array<u8, 11> stub =
            {
                0x4C, 0x8B, 0xD1,
                0xB8, 0x36, 0x00, 0x00, 0x00, /* NtQuerySystemInformation */
                0x0F, 0x05,
                0xC3
            };

            void* exec = VirtualAlloc (nullptr, stub.size (), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

            if (!exec)
            {
                return {};
            }

            std::memcpy (exec, stub.data (), stub.size ());

            return {reinterpret_cast<NTSTATUS(WINAPI*)(ULONG, PVOID, ULONG, PULONG)>(exec)};
        }

        void init_syscalls () noexcept
        {
            read_syscall = build_read_syscall ();
            write_syscall = build_write_syscall ();
            open_process_syscall = build_open_process_syscall ();
            close_syscall = build_close_syscall ();
            allocate_virtual_syscall = build_allocate_virtual_syscall ();
            protect_virtual_syscall = build_protect_virtual_syscall ();
            query_virtual_syscall = build_query_virtual_syscall ();
            query_info_process_syscall = build_query_info_process_syscall ();
            query_system_info_syscall = build_query_system_info_syscall ();
        }

        uptr get_peb () noexcept
        {
            HANDLE handle = proc_handle;

            if (!handle || !query_info_process_syscall)
            {
                return {0};
            }

            PROCESS_BASIC_INFORMATION process_basic_info;
            ULONG return_len = 0;
            NTSTATUS status = query_info_process_syscall (handle, ProcessBasicInformation, &process_basic_info, sizeof (process_basic_info), &return_len);

            if (!NT_SUCCESS (status))
            {
                return {0};
            }

            return {reinterpret_cast<uptr>(process_basic_info.PebBaseAddress)};
        }

        uptr find_process_id (std::string_view process_name) noexcept
        {
            if (!query_system_info_syscall)
            {
                return {0};
            }

            i32 wide_len = MultiByteToWideChar (CP_UTF8, 0, process_name.data (), i32 (process_name.size ()), nullptr, 0);

            if (!wide_len)
            {
                return {0};
            }

            std::wstring target (wide_len, L'\0');
            MultiByteToWideChar (CP_UTF8, 0, process_name.data (), i32 (process_name.size ()), &target[0], wide_len);

            ULONG size = 0x10000;
            std::vector<u8> buffer (size);
            ULONG return_len = 0;
            NTSTATUS status = 0;

            while ((status = query_system_info_syscall (5, buffer.data (), size, &return_len)) == NTSTATUS (0xC0000004)) /* SystemProcessInformation */
            {
                size = return_len + 0x1000;
                buffer.resize (size);
            }

            if (!NT_SUCCESS (status))
            {
                return {0};
            }

            u8* ptr = buffer.data ();

            while (ptr)
            {
                system_process_info_t* process_info = reinterpret_cast<system_process_info_t*>(ptr);

                if (process_info->ImageName.Buffer && process_info->ImageName.Length)
                {
                    std::wstring name (process_info->ImageName.Buffer, process_info->ImageName.Length / sizeof (wchar_t));

                    if (_wcsicmp (name.c_str (), target.c_str ()) == 0)
                    {
                        return {reinterpret_cast<uptr>(process_info->UniqueProcessId)};
                    }
                }

                if (!process_info->NextEntryOffset)
                {
                    break;
                }

                ptr += process_info->NextEntryOffset;
            }

            return {0};
        }
    } // namespace helper

    bool open_process (std::string_view process_name) noexcept
    {
        close_process ();
        helper::init_syscalls ();

        if (!helper::open_process_syscall)
        {
            close_process ();

            return {false};
        }

        uptr pid = helper::find_process_id (process_name);

        if (!pid)
        {
            close_process ();

            return {false};
        }

        helper::object_attributes_t attributes{};
        attributes.Length = sizeof (helper::object_attributes_t);

        CLIENT_ID client_id;
        client_id.UniqueProcess = reinterpret_cast<HANDLE>(pid);
        client_id.UniqueThread = nullptr;

        HANDLE handle = nullptr;
        NTSTATUS status = helper::open_process_syscall (&handle, PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, &attributes, &client_id);

        if (!NT_SUCCESS (status) || !handle)
        {
            close_process ();

            return {false};
        }

        helper::proc_handle = handle;

        return {true};
    }

    void close_process () noexcept
    {
        if (helper::proc_handle && helper::close_syscall)
        {
            helper::close_syscall (helper::proc_handle);
            helper::proc_handle = nullptr;
        }

        if (helper::read_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::read_syscall), 0, MEM_RELEASE);
            helper::read_syscall = nullptr;
        }

        if (helper::write_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::write_syscall), 0, MEM_RELEASE);
            helper::write_syscall = nullptr;
        }

        if (helper::open_process_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::open_process_syscall), 0, MEM_RELEASE);
            helper::open_process_syscall = nullptr;
        }

        if (helper::close_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::close_syscall), 0, MEM_RELEASE);
            helper::close_syscall = nullptr;
        }

        if (helper::allocate_virtual_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::allocate_virtual_syscall), 0, MEM_RELEASE);
            helper::allocate_virtual_syscall = nullptr;
        }

        if (helper::protect_virtual_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::protect_virtual_syscall), 0, MEM_RELEASE);
            helper::protect_virtual_syscall = nullptr;
        }

        if (helper::query_virtual_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::query_virtual_syscall), 0, MEM_RELEASE);
            helper::query_virtual_syscall = nullptr;
        }

        if (helper::query_info_process_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::query_info_process_syscall), 0, MEM_RELEASE);
            helper::query_info_process_syscall = nullptr;
        }

        if (helper::query_system_info_syscall)
        {
            VirtualFree (reinterpret_cast<LPVOID>(helper::query_system_info_syscall), 0, MEM_RELEASE);
            helper::query_system_info_syscall = nullptr;
        }
    }

    HANDLE get_process_handle () noexcept
    {
        return {helper::proc_handle};
    }

    nt_read_fn get_read_syscall () noexcept
    {
        return {helper::read_syscall};
    }

    nt_write_fn get_write_syscall () noexcept
    {
        return {helper::write_syscall};
    }

    uptr get_base_address () noexcept
    {
        uptr peb = helper::get_peb ();

        if (!peb)
        {
            return {0};
        }

        return {read<uptr> (peb + 0x10)}; /* PEB -> ImageBaseAddress */
    }

    uptr get_module (std::string_view module_name) noexcept
    {
        uptr peb = helper::get_peb ();

        if (!peb || !helper::read_syscall)
        {
            return {0};
        }

        i32 wide_len = MultiByteToWideChar (CP_UTF8, 0, module_name.data (), i32 (module_name.size ()), nullptr, 0);

        if (!wide_len)
        {
            return {0};
        }

        std::wstring target (wide_len, L'\0');
        MultiByteToWideChar (CP_UTF8, 0, module_name.data (), i32 (module_name.size ()), &target[0], wide_len);

        uptr ldr = read<uptr> (peb + 0x18);

        if (!ldr)
        {
            return {0};
        }

        uptr head = ldr + 0x10;
        uptr entry = read<uptr> (head);

        while (entry && entry != head)
        {
            helper::ldr_data_table_entry_t module = read<helper::ldr_data_table_entry_t> (entry);

            if (module.BaseDllName.Buffer && module.BaseDllName.Length)
            {
                std::wstring name (module.BaseDllName.Length / sizeof (wchar_t), L'\0');
                SIZE_T bytes_read = 0;
                NTSTATUS status = helper::read_syscall (helper::proc_handle, module.BaseDllName.Buffer, &name[0], module.BaseDllName.Length, &bytes_read);

                if (NT_SUCCESS (status) && _wcsicmp (name.c_str (), target.c_str ()) == 0)
                {
                    return {reinterpret_cast<uptr>(module.DllBase)};
                }
            }

            entry = reinterpret_cast<uptr>(module.InLoadOrderLinks.Flink);
        }

        return {0};
    }

    void* allocate (uptr address, usize size, unsigned long type, unsigned long new_protect) noexcept
    {
        if (!helper::proc_handle || !helper::allocate_virtual_syscall)
        {
            return {nullptr};
        }

        PVOID base = reinterpret_cast<PVOID>(address);
        SIZE_T region_size = size;

        NTSTATUS status = helper::allocate_virtual_syscall (helper::proc_handle, &base, 0, &region_size, type, new_protect);

        if (!NT_SUCCESS (status))
        {
            return {nullptr};
        }

        return {base};
    }

    bool protect (uptr address, usize size, unsigned long new_protect, unsigned long* old_protect) noexcept
    {
        if (!helper::proc_handle || !helper::protect_virtual_syscall)
        {
            return {false};
        }

        PVOID base = reinterpret_cast<PVOID>(address);
        SIZE_T region_size = size;
        ULONG old = 0;

        NTSTATUS status = helper::protect_virtual_syscall (helper::proc_handle, &base, &region_size, new_protect, &old);

        if (!NT_SUCCESS (status))
        {
            return {false};
        }

        if (old_protect)
        {
            *old_protect = old;
        }

        return {true};
    }

    bool query (uptr address, MEMORY_BASIC_INFORMATION& out) noexcept
    {
        if (!helper::proc_handle || !helper::query_virtual_syscall)
        {
            return {false};
        }

        SIZE_T return_len = 0;
        NTSTATUS status = helper::query_virtual_syscall (helper::proc_handle, reinterpret_cast<PVOID>(address), 0, &out, sizeof (out), &return_len);

        return {NT_SUCCESS (status)};
    }

    std::string read_string (uptr address) noexcept
    {
        if (!helper::proc_handle || !helper::read_syscall)
        {
            return {};
        }

        helper::string_t str = read<helper::string_t> (address);

        if (!str.Length)
        {
            return {};
        }

        uptr data_ptr;

        if (str.Capacity < 16)
        {
            data_ptr = address;
        }
        else
        {
            std::memcpy (&data_ptr, str.Buffer.data (), sizeof (data_ptr));

            if (!data_ptr)
            {
                return {};
            }
        }

        std::string result;
        result.resize (str.Length);

        SIZE_T bytes_read = 0;
        NTSTATUS status = helper::read_syscall (helper::proc_handle, reinterpret_cast<PVOID>(data_ptr), result.data (), str.Length, &bytes_read);

        if (!NT_SUCCESS (status))
        {
            return {};
        }

        return {result};
    }

    void write_string (uptr address, std::string_view value) noexcept
    {
        if (!helper::proc_handle || !helper::write_syscall)
        {
            return;
        }

        helper::string_t str = read<helper::string_t> (address);

        if (!str.Capacity)
        {
            return;
        }

        uptr target_ptr;

        if (str.Capacity < 16)
        {
            target_ptr = address;
        }
        else
        {
            std::memcpy (&target_ptr, str.Buffer.data (), sizeof (target_ptr));

            if (!target_ptr)
            {
                return;
            }
        }

        usize write_len = (std::min) (value.size (), str.Capacity);

        if (write_len)
        {
            SIZE_T bytes_written = 0;
            helper::write_syscall (helper::proc_handle, reinterpret_cast<PVOID>(target_ptr), reinterpret_cast<PVOID>(const_cast<char*>(value.data ())), write_len, &bytes_written);
        }

        char null_char = '\0';
        helper::write_syscall (helper::proc_handle, reinterpret_cast<PVOID>(target_ptr + write_len), &null_char, 1, nullptr);

        write<usize> (address + 0x10, write_len);
    }
} // namespace memory
