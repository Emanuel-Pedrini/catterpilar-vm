#include "headers/vm.h"


#define IRA iregs[OPERAND_A(i)].value
#define IRB iregs[OPERAND_B(i)].value
#define IRC iregs[OPERAND_C(i)].value
#define IR(n) iregs[n].value
#define ALLOCIR iregs[ALLOCATOR_COUNTER_INDEX].value

#define FRA fregs[OPERAND_A(i)].value
#define FRB fregs[OPERAND_B(i)].value
#define FRC fregs[OPERAND_C(i)].value
#define FR(n) iregs[n].value

#define FL iregs[COMP_FLAG_INDEX].value

#define ICA ((int8_t)OPERAND_A(i))
#define ICB ((int8_t)OPERAND_B(i))
#define ICC ((int8_t)OPERAND_C(i))

#define FCA ((int8_t)OPERAND_A(i))
#define FCB ((int8_t)OPERAND_B(i))
#define FCC ((int8_t)OPERAND_C(i))

#define MUTIP(v) ip = ip + v;

#define OP32(x, y, op) (int32_t)((uint32_t)(x) op (uint32_t)(y))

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

    VMRegisterInteger* irgs = calloc(niregs, sizeof(VMRegisterInteger));
    vm -> niregs = niregs;
    vm -> integer_registers = irgs;

    VMRegisterFloating* frgs = calloc(nfregs, sizeof(VMRegisterFloating));
    vm -> nfregs = nfregs;
    vm -> floating_registers = frgs;

    uint8_t* vmem = (uint8_t*)calloc(1, budget);
    vm -> memory = vmem;

    vm -> integer_registers[ALLOCATOR_COUNTER_INDEX].value = 0;

    return vm;
}

void VirtualMachine_setup_program(VirtualMachine* vm)
{

}

#define DISPATCH do {\
    i = *ip++;\
    printf("INDEX(%d) A : %d, B : %d, C : %d, D : %d, E : %d, F : %d, G : %d, H : %d\n", ip - p -> bytes, iregs[0].value, iregs[1].value, iregs[2].value, iregs[3].value, iregs[4].value, iregs[5].value, iregs[6].value, iregs[7].value);\
    goto *labels[OPERATOR(i)];} while (0);

#define OPLABEL(op) [op] = &&op 
int VirtualMachine_run_program(VirtualMachine* vm, Program* p)
{
    static const void* labels[256] = {
        [0 ... 255] = &&op_invalid,

        OPLABEL(VMOpcode_IntegerAddition_RegConst),
        OPLABEL(VMOpcode_IntegerSubtraction_RegConst),
        OPLABEL(VMOpcode_IntegerMultiplication_RegConst),
        OPLABEL(VMOpcode_IntegerDivision_RegConst),

        OPLABEL(VMOpcode_IntegerAddition_RegReg),
        OPLABEL(VMOpcode_IntegerSubtraction_RegReg),
        OPLABEL(VMOpcode_IntegerMultiplication_RegReg),
        OPLABEL(VMOpcode_IntegerDivision_RegReg),

        OPLABEL(VMOpcode_IntegerAddition_RegConstDest),
        OPLABEL(VMOpcode_IntegerSubtraction_RegConstDest),
        OPLABEL(VMOpcode_IntegerMultiplication_RegConstDest),
        OPLABEL(VMOpcode_IntegerDivision_RegConstDest), 

        OPLABEL(VMOpcode_IntegerAddition_RegRegDest),
        OPLABEL(VMOpcode_IntegerSubtraction_RegRegDest),
        OPLABEL(VMOpcode_IntegerMultiplication_RegRegDest),
        OPLABEL(VMOpcode_IntegerDivision_RegRegDest), 
        
        OPLABEL(VMOpcode_Move_RegConst),
        OPLABEL(VMOpcode_Move32_RegConst),

        OPLABEL(VMOpcode_FloatAddition_RegConst),
        OPLABEL(VMOpcode_FloatSubtraction_RegConst),
        OPLABEL(VMOpcode_FloatMultiplication_RegConst),

        OPLABEL(VMOpcode_FloatAddition_RegReg),
        OPLABEL(VMOpcode_FloatSubtraction_RegReg),
        OPLABEL(VMOpcode_FloatMultiplication_RegReg),

        OPLABEL(VMOpcode_FloatAddition_RegConstDest),
        OPLABEL(VMOpcode_FloatSubtraction_RegConstDest),
        OPLABEL(VMOpcode_FloatMultiplication_RegConstDest),

        OPLABEL(VMOpcode_FloatAddition_RegRegDest),
        OPLABEL(VMOpcode_FloatSubtraction_RegRegDest),
        OPLABEL(VMOpcode_FloatMultiplication_RegRegDest),
        
        OPLABEL(VMOpcode_MoveF_RegConst),
        OPLABEL(VMOpcode_MoveF32_RegConst),

        OPLABEL(VMOpcode_CompareLower_Integer_RegConst),
        OPLABEL(VMOpcode_CompareLower_Integer_RegConstDest),
        OPLABEL(VMOpcode_CompareLower_Integer_RegReg),
        OPLABEL(VMOpcode_CompareLower_Integer_RegRegDest),

        OPLABEL(VMOpcode_CompareBigger_Integer_RegConst),
        OPLABEL(VMOpcode_CompareBigger_Integer_RegConstDest),
        OPLABEL(VMOpcode_CompareBigger_Integer_RegReg),
        OPLABEL(VMOpcode_CompareBigger_Integer_RegRegDest),

        OPLABEL(VMOpcode_CompareEqual_Integer_RegConst),
        OPLABEL(VMOpcode_CompareEqual_Integer_RegConstDest),
        OPLABEL(VMOpcode_CompareEqual_Integer_RegReg),
        OPLABEL(VMOpcode_CompareEqual_Integer_RegRegDest),

        OPLABEL(VMOpcode_IfFlagIsZeroGoto_RegReg),
        OPLABEL(VMOpcode_IfFlagIsNotZeroGoto_RegReg),
        OPLABEL(VMOpcode_IfFlagIsNotZeroGoto),
        OPLABEL(VMOpcode_IfFlagIsZeroGoto),

        OPLABEL(VMOpcode_Bitwise_AND_RegConst),
        OPLABEL(VMOpcode_Bitwise_AND_RegConstDest),
        OPLABEL(VMOpcode_Bitwise_AND_RegReg),
        OPLABEL(VMOpcode_Bitwise_AND_RegRegDest),

        OPLABEL(VMOpcode_Bitwise_OR_RegConst),
        OPLABEL(VMOpcode_Bitwise_OR_RegConstDest),
        OPLABEL(VMOpcode_Bitwise_OR_RegReg),
        OPLABEL(VMOpcode_Bitwise_OR_RegRegDest),

        OPLABEL(VMOpcode_Bitwise_XOR_RegConst),
        OPLABEL(VMOpcode_Bitwise_XOR_RegConstDest),
        OPLABEL(VMOpcode_Bitwise_XOR_RegReg),
        OPLABEL(VMOpcode_Bitwise_XOR_RegRegDest),

        OPLABEL(VMOpcode_Bitwise_ShiftLeft_RegConst),
        OPLABEL(VMOpcode_Bitwise_ShiftLeft_RegConstDest),
        OPLABEL(VMOpcode_Bitwise_ShiftLeft_RegReg),
        OPLABEL(VMOpcode_Bitwise_ShiftLeft_RegRegDest),

        OPLABEL(VMOpcode_Bitwise_NOT_RegConst),
        OPLABEL(VMOpcode_Bitwise_NOT_RegConstDest),
        OPLABEL(VMOpcode_Bitwise_NOT_RegReg),
        OPLABEL(VMOpcode_Bitwise_NOT_RegRegDest),

        OPLABEL(VMOpcode_Bitwise_ShiftRight_RegConst),
        OPLABEL(VMOpcode_Bitwise_ShiftRight_RegConstDest),
        OPLABEL(VMOpcode_Bitwise_ShiftRight_RegReg),
        OPLABEL(VMOpcode_Bitwise_ShiftRight_RegRegDest),


        OPLABEL(VMOpcode_Store_Integer_8_Reg),
        OPLABEL(VMOpcode_Store_Integer_8_Const),

        OPLABEL(VMOpcode_Load_Integer_8),

        OPLABEL(VMOpcode_Store_Integer_16_Reg),
        OPLABEL(VMOpcode_Store_Integer_16_Const),

        OPLABEL(VMOpcode_Load_Integer_16),

        OPLABEL(VMOpcode_Store_Integer_32_Reg),
        OPLABEL(VMOpcode_Store_Integer_32_Const),

        OPLABEL(VMOpcode_Load_Integer_32),

        OPLABEL(VMOpcode_Store_Integer_64_Reg),
        OPLABEL(VMOpcode_Store_Integer_64_Const),

        OPLABEL(VMOpcode_Load_Integer_64),

        OPLABEL(VMOpcode_IncrementAllocator),
        OPLABEL(VMOpcode_DecrementAllocator),

        OPLABEL(VMOpcode_IncrementAllocator_ByX),
        OPLABEL(VMOpcode_DecrementAllocator_ByX),

        OPLABEL(VMOpcode_Move_RegReg),
        OPLABEL(STOP)
    };

    VirtualMachine_setup_program(vm);
    
    VMRegisterInteger* iregs = vm -> integer_registers;
    VMRegisterFloating* fregs = vm -> floating_registers;

    const VMWord* prog = p -> bytes;
    const Dsize prog_size = p -> size;
    const VMWord* end = prog + prog_size;
    VMWord* ip = p -> bytes;
    uint32_t i;

    DISPATCH

op_invalid: return 3;

VMOpcode_Move_RegConst: IRA = (ICB); DISPATCH;
VMOpcode_Move_RegReg: IRA = IRB; DISPATCH;
VMOpcode_Move32_RegConst: IRA = (VMWord)(*ip++); DISPATCH;

VMOpcode_IntegerAddition_RegConst: IRA = (IRA + (ICB)); DISPATCH;
VMOpcode_IntegerSubtraction_RegConst: IRA = (IRA - (ICB)); DISPATCH;
VMOpcode_IntegerMultiplication_RegConst: IRA = (IRA * (ICB)); DISPATCH;
VMOpcode_IntegerDivision_RegConst: IRA = (int32_t)(IRA / (ICB)); DISPATCH;

VMOpcode_IntegerAddition_RegReg: IRA = (IRA + (IRB)); DISPATCH;
VMOpcode_IntegerSubtraction_RegReg: IRA = (IRA - (IRB)); DISPATCH;
VMOpcode_IntegerMultiplication_RegReg: IRA = (IRA * (IRB)); DISPATCH;
VMOpcode_IntegerDivision_RegReg: IRA = (int32_t)(IRA / (IRB)); DISPATCH;

VMOpcode_IntegerAddition_RegConstDest: IRC = (IRA + (ICB)); DISPATCH;
VMOpcode_IntegerSubtraction_RegConstDest: IRC = (IRA - (ICB)); DISPATCH;
VMOpcode_IntegerMultiplication_RegConstDest: IRC = (IRA * (ICB)); DISPATCH;
VMOpcode_IntegerDivision_RegConstDest: IRC = (int32_t)(IRA / (ICB)); DISPATCH;

VMOpcode_IntegerAddition_RegRegDest: IRC = (IRA + (IRB)); DISPATCH;
VMOpcode_IntegerSubtraction_RegRegDest: IRC = (IRA - (IRB)); DISPATCH;
VMOpcode_IntegerMultiplication_RegRegDest: IRC = (IRA * (IRB)); DISPATCH;
VMOpcode_IntegerDivision_RegRegDest: IRC = (int32_t)(IRA / (IRB)); DISPATCH;

VMOpcode_FloatAddition_RegConst: ; DISPATCH;
VMOpcode_FloatSubtraction_RegConst: ; DISPATCH;
VMOpcode_FloatMultiplication_RegConst: ; DISPATCH;

VMOpcode_FloatAddition_RegReg: ; DISPATCH;
VMOpcode_FloatSubtraction_RegReg: ; DISPATCH;
VMOpcode_FloatMultiplication_RegReg: ; DISPATCH;

VMOpcode_FloatAddition_RegConstDest: ; DISPATCH;
VMOpcode_FloatSubtraction_RegConstDest: ; DISPATCH;
VMOpcode_FloatMultiplication_RegConstDest: ; DISPATCH;

VMOpcode_FloatAddition_RegRegDest: ; DISPATCH;
VMOpcode_FloatSubtraction_RegRegDest: ; DISPATCH;
VMOpcode_FloatMultiplication_RegRegDest: ; DISPATCH;

VMOpcode_MoveF_RegConst: ; DISPATCH;
VMOpcode_MoveF32_RegConst: ; DISPATCH;

VMOpcode_IfFlagIsNotZeroGoto: if (FL != 0) {MUTIP(ICA)}; DISPATCH;
VMOpcode_IfFlagIsZeroGoto: if (FL == 0) {MUTIP(ICA)}; DISPATCH;
VMOpcode_IfFlagIsNotZeroGoto_RegReg: if (FL != 0) {MUTIP(IRA)}; DISPATCH;
VMOpcode_IfFlagIsZeroGoto_RegReg: if (FL == 0) {MUTIP(IRA)}; DISPATCH;

VMOpcode_CompareLower_Integer_RegConst: FL = (IRA < (ICB)); DISPATCH;
VMOpcode_CompareLower_Integer_RegConstDest: IRC = (IRA < (ICB)); DISPATCH;
VMOpcode_CompareLower_Integer_RegReg: FL = (IRA < (IRB)); DISPATCH;
VMOpcode_CompareLower_Integer_RegRegDest: IRC = (IRA < (IRB)); DISPATCH;

VMOpcode_CompareBigger_Integer_RegConst: FL = (IRA > (ICB)); DISPATCH;
VMOpcode_CompareBigger_Integer_RegConstDest: IRC = (IRA > (ICB)); DISPATCH;
VMOpcode_CompareBigger_Integer_RegReg: FL = (IRA > (IRB)); DISPATCH;
VMOpcode_CompareBigger_Integer_RegRegDest: IRC = (IRA > (IRB)); DISPATCH;

VMOpcode_CompareEqual_Integer_RegConst: FL = (IRA == (ICB)); DISPATCH;
VMOpcode_CompareEqual_Integer_RegConstDest: IRC = (IRA == (ICB)); DISPATCH;
VMOpcode_CompareEqual_Integer_RegReg: FL = (IRA == (IRB)); DISPATCH;
VMOpcode_CompareEqual_Integer_RegRegDest: IRC = (IRA == (IRB)); DISPATCH;

VMOpcode_Bitwise_AND_RegConst: IRA = (IRA & (ICB)); DISPATCH;
VMOpcode_Bitwise_AND_RegConstDest: IRC = (IRA & (ICB)); DISPATCH;
VMOpcode_Bitwise_AND_RegReg: IRA = (IRA & (IRB)) ; DISPATCH;
VMOpcode_Bitwise_AND_RegRegDest: IRC = (IRA & (IRB)); DISPATCH;

VMOpcode_Bitwise_OR_RegConst: IRA = (IRA | (ICB)); DISPATCH;
VMOpcode_Bitwise_OR_RegConstDest: IRC = (IRA | (ICB)); DISPATCH;
VMOpcode_Bitwise_OR_RegReg: IRA = (IRA | (IRB)); DISPATCH;
VMOpcode_Bitwise_OR_RegRegDest: IRC = (IRA | (IRB)); DISPATCH;

VMOpcode_Bitwise_XOR_RegConst: IRA = (IRA ^ (ICB)); DISPATCH;
VMOpcode_Bitwise_XOR_RegConstDest: IRC = (IRA ^ (ICB)); DISPATCH;
VMOpcode_Bitwise_XOR_RegReg: IRA = (IRA ^ (ICB)); DISPATCH;
VMOpcode_Bitwise_XOR_RegRegDest: IRC = (IRA ^ (IRB)); DISPATCH;

VMOpcode_Bitwise_ShiftLeft_RegConst: IRA = (IRA << (ICB)); DISPATCH;
VMOpcode_Bitwise_ShiftLeft_RegConstDest: IRC = (IRA << (ICB)); DISPATCH;
VMOpcode_Bitwise_ShiftLeft_RegReg: IRA = (IRA << (IRB)); DISPATCH;
VMOpcode_Bitwise_ShiftLeft_RegRegDest: IRC = (IRA << (IRB)); DISPATCH;

VMOpcode_Bitwise_ShiftRight_RegConst: IRA = (IRA >> (ICB)); DISPATCH;
VMOpcode_Bitwise_ShiftRight_RegConstDest: IRC = (IRA >> (ICB)); DISPATCH;
VMOpcode_Bitwise_ShiftRight_RegReg: IRA = (IRA >> (IRB)); DISPATCH;
VMOpcode_Bitwise_ShiftRight_RegRegDest: IRC = (IRA >> (IRB)); DISPATCH;

VMOpcode_Bitwise_NOT_RegConst: IRA = (~(ICB)); DISPATCH;
VMOpcode_Bitwise_NOT_RegConstDest: IRA = (~(ICB)); DISPATCH;
VMOpcode_Bitwise_NOT_RegReg: IRA = (~IRA); DISPATCH;
VMOpcode_Bitwise_NOT_RegRegDest: IRB = (~IRA); DISPATCH;

VMOpcode_Store_Integer_8_Reg: ; vm -> memory[ALLOCIR] = IRA; ALLOCIR++; DISPATCH;
VMOpcode_Store_Integer_8_Const: vm -> memory[ALLOCIR] = ICA; ALLOCIR++; DISPATCH;

VMOpcode_Load_Integer_8: IRA = vm -> memory[*ip++]; DISPATCH;

VMOpcode_Store_Integer_16_Reg: ; DISPATCH;
VMOpcode_Store_Integer_16_Const: ; DISPATCH;

VMOpcode_Load_Integer_16: ; DISPATCH;

VMOpcode_Store_Integer_32_Reg: ; DISPATCH;
VMOpcode_Store_Integer_32_Const: ; DISPATCH;

VMOpcode_Load_Integer_32: ; DISPATCH;

VMOpcode_Store_Integer_64_Reg: ; DISPATCH;
VMOpcode_Store_Integer_64_Const: ; DISPATCH;

VMOpcode_Load_Integer_64: ; DISPATCH;

VMOpcode_IncrementAllocator: ALLOCIR++; DISPATCH;
VMOpcode_DecrementAllocator: ALLOCIR--; DISPATCH;

VMOpcode_IncrementAllocator_ByX: ALLOCIR + *ip++; DISPATCH;
VMOpcode_DecrementAllocator_ByX: ALLOCIR - *ip++; DISPATCH;

STOP: return 0;
}

void VirtualMachine_kill(VirtualMachine* vm)
{
    free(vm -> integer_registers);
    free(vm -> floating_registers);
    free(vm -> memory);
    free(vm);
}
