#ifndef WINDOWSH
#define WINDOWSH

#include <stdio.h>
#include <string.h>
#include <windows.h>
void* windows_jit_alloc(unsigned char* bytecode, long bytecode_size, long alloc_size);
void windows_jit_dealloc(void* mem);

#endif