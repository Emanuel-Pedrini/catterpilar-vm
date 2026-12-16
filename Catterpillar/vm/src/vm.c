#include "headers/vm.h"


#define INTEGER_REGISTER_A iregs[OPERAND_A(i)]
#define INTEGER_REGISTER_B iregs[OPERAND_B(i)]
#define INTEGER_REGISTER_C iregs[OPERAND_C(i)]
#define INTEGER_REGISTER(n) iregs[n]
#define ALLOCATOR_INTEGER_REGISTER iregs[ALLOCATOR_COUNTER_INDEX]

#define FLOATING_REGISTER_A fregs[OPERAND_A(i)]
#define FLOATING_REGISTER_B fregs[OPERAND_B(i)]
#define FLOATING_REGISTER_C fregs[OPERAND_C(i)]
#define FLOATING_REGISTER(n) fregs[n]

#define COMPARISON_FLAG local_flag

#define INTEGER_IMMEDIATE_A ((VMByte)OPERAND_A(i))
#define INTEGER_IMMEDIATE_B ((VMByte)OPERAND_B(i))
#define INTEGER_IMMEDIATE_C ((VMByte)OPERAND_C(i))
#define INTEGER_IMMEDIATE_BC ((VMWord)OPERAND_BC(i))

#define FCA ((int8_t)OPERAND_A(i))
#define FCB ((int8_t)OPERAND_B(i))
#define FCC ((int8_t)OPERAND_C(i))

#define ADD_PROGRAM_COUNTER(v) *ip = *ip + v;
#define SET_PROGRAM_COUNTER(v) ip = ((VMInstr*)prog + (v));

// PROGRAM
Program* Program_new(VMInstr* bytes, Dsize size)
{
    Program* P = malloc(sizeof(Program));
    P -> size = size;
    P -> bytes = bytes;
    return P;
}

void Program_kill(Program* p)
{
    free(p);
    p = NULL;
}

// VM
VirtualMachine* VirtualMachine_new(int niregs, int nfregs, unsigned long budget)
{
    VirtualMachine* vm = malloc(sizeof(VirtualMachine));
    vm -> nregs = niregs + nfregs;
    vm -> running = 0;

    VMRegisterInteger* irgs = calloc(256, sizeof(VMRegisterInteger));
    vm -> niregs = niregs;
    vm -> integer_registers = irgs;

    VMRegisterFloating* frgs = calloc(nfregs, sizeof(VMRegisterFloating));
    vm -> nfregs = nfregs;
    vm -> floating_registers = frgs;

    uint8_t* vmem = (uint8_t*)calloc(1, budget);
    vm -> memory = vmem;

    vm -> integer_registers[ALLOCATOR_COUNTER_INDEX] = 0;

    return vm;
}

void VirtualMachine_setup_program(VirtualMachine* vm)
{

}

#define DISPATCH do {\
    i = *ip++;\
    goto *labels[OPERATOR(i)];} while (0);

#define OPLABEL(op) [op] = &&op 
int VirtualMachine_run_program(VirtualMachine* vm, Program* p)
{
    static const void* labels[256] = {
    [0 ... 255] = &&Escape_InvalidInstruction,
    OPLABEL(VMOpcode_Integer_Subtraction_RegisterA_With_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Integer_Addition_RegisterA_With_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Integer_Multiplication_RegisterA_With_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Integer_Division_RegisterA_With_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Integer_Subtraction_RegisterA_With_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Integer_Addition_RegisterA_With_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Integer_Multiplication_RegisterA_With_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Integer_Division_RegisterA_With_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Move_Integer_ImmediateBC_Into_RegisterA),
    OPLABEL(VMOpcode_Move_Floating_ImmediateBC_Into_RegisterA),
    OPLABEL(VMOpcode_Compare_Equal_Integer_RegisterA_And_RegisterB),
    OPLABEL(VMOpcode_Compare_Greater_Integer_RegisterA_And_RegisterB),
    OPLABEL(VMOpcode_Compare_Less_Integer_RegisterA_And_RegisterB),
    OPLABEL(VMOpcode_Compare_Equal_Integer_RegisterA_And_ImmediateB),
    OPLABEL(VMOpcode_Compare_Greater_Integer_RegisterA_And_ImmediateB),
    OPLABEL(VMOpcode_Compare_Less_Integer_RegisterA_And_ImmediateB),
    OPLABEL(VMOpcode_If_Flag_Is_Zero_Goto_ImmediateBC),
    OPLABEL(VMOpcode_If_Flag_Is_Not_Zero_Goto_ImmediateBC),
    OPLABEL(VMOpcode_Bitwise_AND_With_RegisterA_And_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_OR_With_RegisterA_And_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_XOR_With_RegisterA_And_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_NOT_With_RegisterA_Into_RegisterB),
    OPLABEL(VMOpcode_Bitwise_ShiftLeft_With_RegisterA_And_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_ShiftRight_With_RegisterA_And_RegisterB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_AND_With_RegisterA_And_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_OR_With_RegisterA_And_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_XOR_With_RegisterA_And_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_NOT_With_ImmediateBC_Into_RegisterA),
    OPLABEL(VMOpcode_Bitwise_ShiftLeft_With_RegisterA_And_ImmediateB_Into_RegisterC),
    OPLABEL(VMOpcode_Bitwise_ShiftRight_With_RegisterA_And_ImmediateB_Into_RegisterC),

    OPLABEL(VMOpcode_If_Compare_Less_Integer_RegisterA_And_ImmediateB_Is_Not_Zero_Goto_ImmediateC),
    OPLABEL(VMOpcode_If_Compare_Less_Integer_RegisterA_And_ImmediateB_Is_Zero_Goto_ImmediateC),

    OPLABEL(VMOpcode_If_Flag_Is_Not_Zero_Goto_A_Else_Goto_B_Register),
    OPLABEL(VMOpcode_If_Flag_Is_Zero_Goto_A_Else_Goto_B_Register),
    OPLABEL(VMOpcode_If_Flag_Is_Not_Zero_Goto_A_Else_Goto_B_Immediate),
    OPLABEL(VMOpcode_If_Flag_Is_Zero_Goto_A_Else_Goto_B_Immediate),

    OPLABEL(VMOpcode_Store_Integer_8_Register),
    OPLABEL(VMOpcode_Store_Integer_8_Immediate),
    OPLABEL(VMOpcode_Load_Integer_8_Register),
    OPLABEL(VMOpcode_Load_Integer_8_Immediate),

    OPLABEL(VMOpcode_Store_Integer_16_Register),
    OPLABEL(VMOpcode_Store_Integer_16_Immediate),
    OPLABEL(VMOpcode_Load_Integer_16_Register),
    OPLABEL(VMOpcode_Load_Integer_16_Immediate),

    OPLABEL(VMOpcode_Store_Integer_32_Register),
    OPLABEL(VMOpcode_Store_Integer_32_Immediate),
    OPLABEL(VMOpcode_Load_Integer_32_Register),
    OPLABEL(VMOpcode_Load_Integer_32_Immediate),

    OPLABEL(VMOpcode_Store_Integer_64_Register),
    OPLABEL(VMOpcode_Store_Integer_64_Immediate),
    OPLABEL(VMOpcode_Load_Integer_64_Register),
    OPLABEL(VMOpcode_Load_Integer_64_Immediate),

    OPLABEL(VMOpcode_Increment_Allocator),
    OPLABEL(VMOpcode_Decrement_Allocator),
    OPLABEL(VMOpcode_Goto_Register),
    OPLABEL(VMOpcode_Goto_ImmediateBC),
    OPLABEL(VMOpcode_Stop_Program)
    };

    VirtualMachine_setup_program(vm);
    
    VMRegisterInteger* iregs = vm -> integer_registers;
    VMRegisterFloating* fregs = vm -> floating_registers;

    const VMInstr* prog = p -> bytes;
    const Dsize prog_size = p -> size;
    const VMInstr* end = prog + prog_size;
    VMInstr* ip = p -> bytes;
    VMInstr i;
    uint8_t* mem = vm -> memory;
    uint32_t local_flag;

    DISPATCH

Escape_InvalidInstruction: 
    return 3;

VMOpcode_Integer_Subtraction_RegisterA_With_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) - (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Integer_Addition_RegisterA_With_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) + (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Integer_Multiplication_RegisterA_With_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) * (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Integer_Division_RegisterA_With_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) / (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Integer_Subtraction_RegisterA_With_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) - (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Integer_Addition_RegisterA_With_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) + (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Integer_Multiplication_RegisterA_With_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) * (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Integer_Division_RegisterA_With_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) / (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Move_Integer_ImmediateBC_Into_RegisterA:
    INTEGER_REGISTER_A = (INTEGER_IMMEDIATE_BC);
    DISPATCH;

VMOpcode_Move_Floating_ImmediateBC_Into_RegisterA:
    DISPATCH;

VMOpcode_Compare_Equal_Integer_RegisterA_And_RegisterB:
    COMPARISON_FLAG = (INTEGER_REGISTER_A == INTEGER_REGISTER_B);
    DISPATCH;

VMOpcode_Compare_Greater_Integer_RegisterA_And_RegisterB:
    COMPARISON_FLAG = (INTEGER_REGISTER_A > INTEGER_REGISTER_B);
    DISPATCH;

VMOpcode_Compare_Less_Integer_RegisterA_And_RegisterB:
    COMPARISON_FLAG = (INTEGER_REGISTER_A < INTEGER_REGISTER_B);
    DISPATCH;

VMOpcode_Compare_Equal_Integer_RegisterA_And_ImmediateB:
    COMPARISON_FLAG = (INTEGER_REGISTER_A == INTEGER_IMMEDIATE_B);
    DISPATCH;

VMOpcode_Compare_Greater_Integer_RegisterA_And_ImmediateB:
    COMPARISON_FLAG = (INTEGER_REGISTER_A > INTEGER_IMMEDIATE_B);
    DISPATCH;

VMOpcode_Compare_Less_Integer_RegisterA_And_ImmediateB:
    COMPARISON_FLAG = (INTEGER_REGISTER_A < INTEGER_IMMEDIATE_B);
    DISPATCH;

VMOpcode_If_Flag_Is_Zero_Goto_ImmediateBC:
    if (COMPARISON_FLAG == 0) {SET_PROGRAM_COUNTER(INTEGER_IMMEDIATE_BC);}
    DISPATCH;

VMOpcode_If_Flag_Is_Not_Zero_Goto_ImmediateBC:
    if (COMPARISON_FLAG) {SET_PROGRAM_COUNTER(INTEGER_IMMEDIATE_BC);}
    DISPATCH;

VMOpcode_Bitwise_AND_With_RegisterA_And_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) & (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Bitwise_OR_With_RegisterA_And_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) | (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Bitwise_XOR_With_RegisterA_And_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) ^ (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Bitwise_NOT_With_RegisterA_Into_RegisterB:
    INTEGER_REGISTER_B = (~(INTEGER_REGISTER_A));
    DISPATCH;

VMOpcode_Bitwise_ShiftLeft_With_RegisterA_And_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) << (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Bitwise_ShiftRight_With_RegisterA_And_RegisterB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) >> (INTEGER_REGISTER_B));
    DISPATCH;

VMOpcode_Bitwise_AND_With_RegisterA_And_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) & (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Bitwise_OR_With_RegisterA_And_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) | (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Bitwise_XOR_With_RegisterA_And_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) ^ (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Bitwise_NOT_With_ImmediateBC_Into_RegisterA:
    INTEGER_REGISTER_C = (~(INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Bitwise_ShiftLeft_With_RegisterA_And_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) << (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_Bitwise_ShiftRight_With_RegisterA_And_ImmediateB_Into_RegisterC:
    INTEGER_REGISTER_C = ((INTEGER_REGISTER_A) >> (INTEGER_IMMEDIATE_B));
    DISPATCH;

VMOpcode_If_Compare_Less_Integer_RegisterA_And_ImmediateB_Is_Not_Zero_Goto_ImmediateC:
    if ((INTEGER_REGISTER_A < INTEGER_IMMEDIATE_B)) {SET_PROGRAM_COUNTER(INTEGER_IMMEDIATE_C);}
    DISPATCH;

VMOpcode_If_Compare_Less_Integer_RegisterA_And_ImmediateB_Is_Zero_Goto_ImmediateC:
    if (!(INTEGER_REGISTER_A < INTEGER_IMMEDIATE_B)) {SET_PROGRAM_COUNTER(INTEGER_IMMEDIATE_C);}
    DISPATCH;

VMOpcode_If_Flag_Is_Not_Zero_Goto_A_Else_Goto_B_Register:
    if (COMPARISON_FLAG) {SET_PROGRAM_COUNTER(INTEGER_REGISTER_A);} else {SET_PROGRAM_COUNTER(INTEGER_REGISTER_B);}
    DISPATCH;

VMOpcode_If_Flag_Is_Zero_Goto_A_Else_Goto_B_Register:
    if (!(COMPARISON_FLAG)) {SET_PROGRAM_COUNTER(INTEGER_REGISTER_A);} else {SET_PROGRAM_COUNTER(INTEGER_REGISTER_B);}
    DISPATCH;

VMOpcode_If_Flag_Is_Not_Zero_Goto_A_Else_Goto_B_Immediate:
    DISPATCH;

VMOpcode_If_Flag_Is_Zero_Goto_A_Else_Goto_B_Immediate:
    DISPATCH;

VMOpcode_Store_Integer_8_Register:
    mem[ALLOCATOR_INTEGER_REGISTER] = (int8_t)(INTEGER_REGISTER_A);
    DISPATCH;

VMOpcode_Store_Integer_8_Immediate:
    mem[ALLOCATOR_INTEGER_REGISTER] = (int8_t)(INTEGER_IMMEDIATE_BC);
    DISPATCH;

VMOpcode_Load_Integer_8_Register:
    DISPATCH;

VMOpcode_Load_Integer_8_Immediate:
    DISPATCH;

VMOpcode_Store_Integer_16_Register:
    DISPATCH;

VMOpcode_Store_Integer_16_Immediate:
    DISPATCH;

VMOpcode_Load_Integer_16_Register:
    DISPATCH;

VMOpcode_Load_Integer_16_Immediate:
    DISPATCH;

VMOpcode_Store_Integer_32_Register:
    DISPATCH;

VMOpcode_Store_Integer_32_Immediate:
    DISPATCH;

VMOpcode_Load_Integer_32_Register:
    DISPATCH;

VMOpcode_Load_Integer_32_Immediate:
    DISPATCH;

VMOpcode_Store_Integer_64_Register:
    DISPATCH;

VMOpcode_Store_Integer_64_Immediate:
    DISPATCH;

VMOpcode_Load_Integer_64_Register:
    DISPATCH;

VMOpcode_Load_Integer_64_Immediate:
    DISPATCH;

VMOpcode_Increment_Allocator:
    DISPATCH;

VMOpcode_Decrement_Allocator:
    DISPATCH;


VMOpcode_Goto_Register:
    SET_PROGRAM_COUNTER(INTEGER_REGISTER_A);
    DISPATCH;

VMOpcode_Goto_ImmediateBC:
    SET_PROGRAM_COUNTER(INTEGER_IMMEDIATE_BC);
    DISPATCH;

VMOpcode_Stop_Program:
    return 0;

}

void VirtualMachine_kill(VirtualMachine* vm)
{
    free(vm -> integer_registers);
    free(vm -> floating_registers);
    free(vm -> memory);
    free(vm);
}
