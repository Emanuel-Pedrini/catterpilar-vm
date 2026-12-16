#include "headers/jit/windows/windows.h"
void* windows_jit_alloc(unsigned char* bytecode, long bytecode_size, long alloc_size)
{
    void* mem = VirtualAlloc(NULL, alloc_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (mem != NULL) memcpy(mem, bytecode, bytecode_size);
    DWORD old;
    VirtualProtect(mem, alloc_size, PAGE_EXECUTE_READ, &old);
    FlushInstructionCache(GetCurrentProcess(), mem, bytecode_size);
    return mem;
}

void windows_jit_dealloc(void* mem)
{
    VirtualFree(mem, 0, MEM_RELEASE);
}