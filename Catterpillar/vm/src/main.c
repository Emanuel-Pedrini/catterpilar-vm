#include "headers/vm.h"
#include "headers/globals.h"
#include "headers/jit/windows/windows.h"

#include <time.h>

#define DEBUG_PERFORMANCE_TIMES_RUN 1

int main() 
{
    VMInstr b[] = {
        ENC32(VMOpcode_Move_Integer_ImmediateBC_Into_RegisterA, 0x4, 999999999),
        ENC(VMOpcode_Integer_Subtraction_RegisterA_With_ImmediateB_Into_RegisterC, 0x4, 0x1, 0x4),
        ENC(VMOpcode_If_Compare_Less_Integer_RegisterA_And_ImmediateB_Is_Zero_Goto_ImmediateC, 0x4, 0x0, 0x1),
        ENC(VMOpcode_Stop_Program, 0x0, 0x0, 0x0)
    };


    Program* p = Program_new(b, sizeof(b) / sizeof(b[0]));
    VirtualMachine* vm = VirtualMachine_new(8, 8, 2LL << 22); // 29 = 1G

    struct timespec s, e;
    timespec_get(&s, TIME_UTC);

    time_t dp;

    for (int i = 0;i < DEBUG_PERFORMANCE_TIMES_RUN;i++)
    {
        VirtualMachine_run_program(vm, p);
    }

    timespec_get(&e, TIME_UTC);

    time_t ns = (((time_t)(e.tv_sec - s.tv_sec) * 1000000000LL) + (e.tv_nsec - s.tv_nsec));
    double secs = ns / 1e9;
    double m = secs / DEBUG_PERFORMANCE_TIMES_RUN;
    printf("Benchmark, %.6fs | M : %.6fs ( %lld ns )\n", secs, m, (ns));

    unsigned char code[] = {0xB8, 0x2A, 0x00, 0x00, 0x00, 0xC3};  
    void* mem = windows_jit_alloc(code, 6, 4096);
    int (*fn)(void) = (int (*)(void))mem;
    printf("%d\n", fn());
    windows_jit_dealloc(mem);
    
    Program_kill(p);
    VirtualMachine_kill(vm);
    return 0;
}