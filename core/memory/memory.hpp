/*
*    MIT License
*    Copyright (c) 2026 0x340
*    Permission is hereby granted, free of charge, to any person obtaining a copy
*    of this software and associated documentation files (the "Software"), to deal
*    in the Software without restriction, including without limitation the rights
*    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
*    copies of the Software, and to permit persons to whom the Software is
*    furnished to do so, subject to the following conditions:
*    The above copyright notice and this permission notice shall be included in all
*    copies or substantial portions of the Software.
*    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
*    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
*    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
*    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
*    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
*    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
*    SOFTWARE.
*/
#pragma once

// core -> misc
#include "../../misc/common.hpp"

/* functions */
using i8 = signed char;
using i16 = short;
using i32 = int;
using i64 = long long;
using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long long;
using f32 = float;
using f64 = double;
using uptr = std::uintptr_t;
using iptr = std::intptr_t;
using usize = std::size_t;

using nt_read_fn = NTSTATUS(WINAPI*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
using nt_write_fn = NTSTATUS(WINAPI*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);

namespace memory
{
    bool open_process (std::string_view process_name) noexcept;
    void close_process () noexcept;

    HANDLE get_process_handle () noexcept;

    uptr get_base_address () noexcept;
    uptr get_module (std::string_view module_name) noexcept;

    bool query (uptr address, MEMORY_BASIC_INFORMATION& out) noexcept;
    bool protect (uptr address, usize size, unsigned long new_protect, unsigned long* old_protect) noexcept;
    void* allocate (uptr address, usize size, unsigned long type, unsigned long new_protect) noexcept;

    std::string read_string (uptr address) noexcept;
    void write_string (uptr address, std::string_view value) noexcept;

    nt_read_fn get_read_syscall () noexcept;
    nt_write_fn get_write_syscall () noexcept;

    template<typename T>
    bool read (uptr address, T& out) noexcept
    {
        nt_read_fn read_function = get_read_syscall ();

        if (!read_function || !get_process_handle ())
        {
            return {false};
        }

        NTSTATUS status = read_function (get_process_handle (), PVOID (address), &out, sizeof (T), nullptr);

        return {NT_SUCCESS (status)};
    }

    template<typename T>
    bool write (uptr address, const T& value) noexcept
    {
        nt_write_fn write_function = get_write_syscall ();

        if (!write_function || !get_process_handle ())
        {
            return {false};
        }

        NTSTATUS status = write_function (get_process_handle (), PVOID (address), PVOID (const_cast<T*> (&value)), sizeof (T), nullptr);

        return {NT_SUCCESS (status)};
    }

    template<typename T>
    T read (uptr address) noexcept
    {
        T value{};
        read (address, value);

        return {value};
    }

    namespace helper
    {
        struct object_attributes_t
        {
            ULONG Length;
            HANDLE RootDirectory;
            PVOID ObjectName;
            ULONG Attributes;
            PVOID SecurityDescriptor;
            PVOID SecurityQualityOfService;
        };

        struct string_t
        {
            std::array<u8, 16> Buffer;
            usize Length;
            usize Capacity;
        };

        struct system_process_info_t
        {
            ULONG            NextEntryOffset;
            ULONG            NumberOfThreads;
            LARGE_INTEGER    WorkingSetPrivateSize;
            ULONG            HardFaultCount;
            ULONG            NumberOfThreadsHighWatermark;
            ULONGLONG        CycleTime;
            LARGE_INTEGER    CreateTime;
            LARGE_INTEGER    UserTime;
            LARGE_INTEGER    KernelTime;
            UNICODE_STRING   ImageName;
            KPRIORITY        BasePriority;
            HANDLE           UniqueProcessId;
        };

        struct ldr_data_table_entry_t
        {
            LIST_ENTRY      InLoadOrderLinks;
            LIST_ENTRY      InMemoryOrderLinks;
            LIST_ENTRY      InInitializationOrderLinks;
            PVOID           DllBase;
            PVOID           EntryPoint;
            ULONG           SizeOfImage;
            UNICODE_STRING  FullDllName;
            UNICODE_STRING  BaseDllName;
        };
    } // namespace helper
    
} // namespace memory
