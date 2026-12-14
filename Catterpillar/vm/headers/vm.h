#ifndef VMH
#define VMH
#include "headers/globals.h"

#define PROGRAM_COUNTER_INDEX 0
#define COMP_FLAG_INDEX 1
#define ALLOCATOR_COUNTER_INDEX 2

#define OPERATOR(i) ((i) & 0xFF)
#define OPERAND_A(i) (((i) >> 8) & 0xFF)
#define OPERAND_B(i) (((i) >> 16) & 0xFF)
#define OPERAND_C(i) (((i) >> 24) & 0xFF)

#define PACK_I64(h, l) (int64_t)(((int64_t) h) << 32 | (int64_t)(l))

#define OPCODE(op) op, op##_RegConst, op##_RegReg, op##_RegRegDest, op##_RegConstDest
#define OPCODE_NODEST(op) op, op##_RegConst, op##_RegReg

typedef enum Enum__InstructionKind : uint8_t
{

    OPCODE(VMOpcode_IntegerSubtraction), 
    OPCODE(VMOpcode_IntegerAddition),
    OPCODE(VMOpcode_IntegerMultiplication),
    OPCODE(VMOpcode_IntegerDivision),

    OPCODE_NODEST(VMOpcode_Move),
    OPCODE_NODEST(VMOpcode_Move32),
    OPCODE_NODEST(VMOpcode_Move64),

    OPCODE(VMOpcode_FloatSubtraction),
    OPCODE(VMOpcode_FloatAddition),
    OPCODE(VMOpcode_FloatMultiplication),
    OPCODE(VMOpcode_FloatDivision),
    
    OPCODE_NODEST(VMOpcode_MoveF),
    OPCODE_NODEST(VMOpcode_MoveF32),
    OPCODE_NODEST(VMOpcode_MoveF64),

    OPCODE(VMOpcode_CompareEqual_Integer),
    OPCODE(VMOpcode_CompareBigger_Integer),
    OPCODE(VMOpcode_CompareLower_Integer),
    
    OPCODE_NODEST(VMOpcode_IfFlagIsZeroGoto),
    OPCODE_NODEST(VMOpcode_IfFlagIsNotZeroGoto),

    OPCODE(VMOpcode_Bitwise_AND),
    OPCODE(VMOpcode_Bitwise_OR),
    OPCODE(VMOpcode_Bitwise_XOR),
    OPCODE(VMOpcode_Bitwise_NOT),
    OPCODE(VMOpcode_Bitwise_ShiftLeft),
    OPCODE(VMOpcode_Bitwise_ShiftRight),

    OPCODE_NODEST(VMOpcode_IfFlagIsNotZeroGoto_CompareLower_Integer),
    OPCODE_NODEST(VMOpcode_IfFlagIsNotZeroGoto_CompareBigger_Integer),
    OPCODE_NODEST(VMOpcode_IfFlagIsNotZeroGoto_CompareEqual_Integer),

    OPCODE_NODEST(VMOpcode_IfFlagIsZeroGoto_CompareLower_Integer),
    OPCODE_NODEST(VMOpcode_IfFlagIsZeroGoto_CompareBigger_Integer),
    OPCODE_NODEST(VMOpcode_IfFlagIsZeroGoto_CompareEqual_Integer),

    VMOpcode_IfFlagIsNotZero_Goto_A_else_Goto_B,
    VMOpcode_IfFlagIsZero_Goto_A_else_Goto_B,

    VMOpcode_Store_Integer_8_Reg,
    VMOpcode_Store_Integer_8_Const,
    VMOpcode_Load_Integer_8,

    VMOpcode_Store_Integer_16_Reg,
    VMOpcode_Store_Integer_16_Const,
    VMOpcode_Load_Integer_16,

    VMOpcode_Store_Integer_32_Reg,
    VMOpcode_Store_Integer_32_Const,
    VMOpcode_Load_Integer_32,

    VMOpcode_Store_Integer_64_Reg,
    VMOpcode_Store_Integer_64_Const,

    VMOpcode_IncrementAllocator,
    VMOpcode_DecrementAllocator,

    VMOpcode_IncrementAllocator_ByX,
    VMOpcode_DecrementAllocator_ByX,

    VMOpcode_Load_Integer_64,

    VMOpcode_Goto,
    STOP
} InstructionKind;

typedef struct Struct__Program
{
    VMInstr* bytes;
    Dsize size;
} Program;
Program* Program_new(VMInstr* bytes, Dsize size);
void Program_kill(Program* p);

typedef struct Struct__VMRegisterInteger
{
    Isize value;
} VMRegisterInteger;

typedef struct Struct__VMRegisterFloating
{
    Fsize value;
} VMRegisterFloating;

typedef struct Struct__VirtualMachine
{
    int nregs;
    int niregs;
    int nfregs;
    int running;

    VMRegisterInteger* integer_registers;
    VMRegisterFloating* floating_registers;
    
    uint8_t* memory;

} VirtualMachine;

VirtualMachine* VirtualMachine_new(int niregs, int nfregs, unsigned long budget);
int VirtualMachine_run_program(VirtualMachine* vm, Program* p);
void VirtualMachine_kill(VirtualMachine* vm);

#endif