#include "headers/vm.h"

#define ENC(op, a, b, c) (((Dsize) (op)) | ((Dsize) (a << 8) ) | ((Dsize) (b << 16) ) | ((Dsize) (c << 24) ))
int main() 
{
    VMInstr b[] = {
        ENC(VMOpcode_Move32_RegConst, 4, 0, 0), 9999,
        ENC(VMOpcode_Move32_RegConst, 3, 0, 0), 23,
        ENC(VMOpcode_IntegerAddition_RegConst, 3, 1, 0),
        ENC(VMOpcode_CompareLower_Integer_RegReg, 3, 4, 0),
        ENC(VMOpcode_IfFlagIsNotZeroGoto, -3, 0, 0),
        ENC(VMOpcode_Store_Integer_8_Const, 9, 0, 0),
        ENC(VMOpcode_Load_Integer_8, 5, 0, 0), 0,
        ENC(VMOpcode_IntegerAddition_RegConst, 5, 47, 0),
        ENC(VMOpcode_Store_Integer_8_Reg, 5, 0, 0),
        ENC(VMOpcode_Load_Integer_8, 6, 0, 0), 1,
        ENC(STOP, 0, 0, 0)
    };
    Program* p = Program_new(b, 8);
    VirtualMachine* vm = VirtualMachine_new(8, 8, 4096);

    VirtualMachine_run_program(vm, p);

    Program_kill(p);
    VirtualMachine_kill(vm);
}