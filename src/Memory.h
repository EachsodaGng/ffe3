#pragma once
#include <cstdint>
#include <Windows.h>

class Memory {
public:
    // Read from process memory
    template<typename T>
    static T Read(uintptr_t address) {
        T value = {};
        ReadProcessMemory(GetCurrentProcess(), (void*)address, &value, sizeof(T), nullptr);
        return value;
    }

    // Write to process memory
    template<typename T>
    static void Write(uintptr_t address, const T& value) {
        WriteProcessMemory(GetCurrentProcess(), (void*)address, (void*)&value, sizeof(T), nullptr);
    }

    // Read string from memory
    static void ReadString(uintptr_t address, char* buffer, size_t size) {
        ReadProcessMemory(GetCurrentProcess(), (void*)address, buffer, size, nullptr);
    }

    // Get module base address
    static uintptr_t GetModuleBase(const char* moduleName) {
        return (uintptr_t)GetModuleHandleA(moduleName);
    }

    // Find pattern in memory
    static uintptr_t FindPattern(const char* pattern, const char* mask);
};
