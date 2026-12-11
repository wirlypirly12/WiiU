#pragma once

#include "../definitions/defs.h"

extern "C" {

    NTSTATUS __stdcall NtReadVirtualMemory(
        HANDLE  ProcessHandle,
        PVOID   BaseAddress,
        PVOID   Buffer,
        SIZE_T  NumberOfBytesToRead,
        PSIZE_T NumberOfBytesRead
    );

    NTSTATUS __stdcall NtWriteVirtualMemory(
        HANDLE  ProcessHandle,
        PVOID   BaseAddress,
        PVOID   Buffer,
        SIZE_T  NumberOfBytesToWrite,
        PSIZE_T NumberOfBytesWritten
    );

}

 
using pNtReadVirtualMemory = NTSTATUS(__stdcall*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
using pNtWriteVirtualMemory = NTSTATUS(__stdcall*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);

class mem {
    DWORD  pid = 0;
    HANDLE handle = nullptr;
    HWND   rblxHWND = nullptr;

    pNtReadVirtualMemory  ReadVirtualMemory = nullptr;
    pNtWriteVirtualMemory WriteVirtualMemory = nullptr;

    DWORD getProcId(const wchar_t* procName);

public:
    mem(const mem&) = delete;
    mem& operator=(const mem&) = delete;

    mem(mem&& other) noexcept;
    mem& operator=(mem&& other) noexcept;

    mem();
    ~mem();

    void* workspace;

    bool attach();
    bool isFocused() const;

    template <typename T>
    T read(uintptr_t address) {
        if (handle == nullptr || handle == INVALID_HANDLE_VALUE)
            return T{};

        T buffer{};
        ReadVirtualMemory(handle, reinterpret_cast<PVOID>(address), &buffer, sizeof(T), nullptr);
        return buffer;
    }

    template <typename T>
    void write(uintptr_t address, const T& value) {
        if (handle == nullptr || handle == INVALID_HANDLE_VALUE)
            return;

        WriteVirtualMemory(
            handle,
            reinterpret_cast<PVOID>(address),
            const_cast<T*>(&value),
            sizeof(T),
            nullptr
        );  
    }

    HWND      getRobloxHWND() const;
    uintptr_t getModuleAddress(const wchar_t* modName);
    bool      initialized() const;
};