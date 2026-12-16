#ifndef VMH
#define VMH
#include "headers/globals.h"

#define PROGRAM_COUNTER_INDEX 0
#define COMP_FLAG_INDEX 1
#define ALLOCATOR_COUNTER_INDEX 2

#define BITS(x) (sizeof(x) * CHAR_BIT)
#define OPERATOR(i) ((VMByte)(i))
#define OPERAND_A(i) ((VMByte)((i) >> (BITS(VMByte) * 1)))
#define OPERAND_B(i) ((VMByte)((i) >> (BITS(VMByte) * 2)))
#define OPERAND_C(i) ((VMByte)((i) >> (BITS(VMByte) * 3)))
#define OPERAND_BC(i) ((VMWord)((i) >> (BITS(VMByte) * 2)))

#define ENC(op, a, b, c) (\
(VMInstr)(VMByte) (op) |\
((VMInstr)(VMByte) (a) << (BITS(VMByte) * 1)) |\
((VMInstr)(VMByte) (b) << (BITS(VMByte) * 2)) |\
((VMInstr)(VMByte) (c) << (BITS(VMByte) * 3)))

#define ENC32(op, a, b) (\
    ((VMInstr)(VMByte) (op) | (VMInstr)(VMByte)(a) << (BITS(VMByte) * 1) | (VMInstr)(VMWord)(b) << (BITS(VMByte) * 2))\
)

#define OPCODE(op) op, op##_RegConst, op##_RegReg, op##_RegRegDest, op##_RegConstDest
#define OPCODE_NODEST(op) op, op##_RegConst, op##_RegReg

typedef enum Enum_InstructionKind : uint16_t
{
    // SIGNED INTEGER OPERATIONS

    // Signed Integer Subtraction between Register A and Register B into Register C.
    VMOpcode_Integer_Subtraction_RegisterA_With_RegisterB_Into_RegisterC,

    // Signed Integer Addition between Register A and Register B into Register C.
    VMOpcode_Integer_Addition_RegisterA_With_RegisterB_Into_RegisterC,

    // Signed Integer Multiplication between Register A and Register B into Register C.
    VMOpcode_Integer_Multiplication_RegisterA_With_RegisterB_Into_RegisterC,

    // Signed Integer Division between Register A and Register B into Register C.
    VMOpcode_Integer_Division_RegisterA_With_RegisterB_Into_RegisterC,

    // Signed Integer Subtraction between Register A and Immediate B into Register C.
    VMOpcode_Integer_Subtraction_RegisterA_With_ImmediateB_Into_RegisterC,

    // Signed Integer Addition between Register A and Immediate B into Register C.
    VMOpcode_Integer_Addition_RegisterA_With_ImmediateB_Into_RegisterC,

    // Signed Integer Multiplication between Register A and Immediate B into Register C.
    VMOpcode_Integer_Multiplication_RegisterA_With_ImmediateB_Into_RegisterC,

    // Signed Integer Division between Register A and Immediate B into Register C.
    VMOpcode_Integer_Division_RegisterA_With_ImmediateB_Into_RegisterC,

    // ============================================================================= //

    // UNSIGNED INTEGER OPERATIONS
    VMOpcode_Unsigned_Subtraction_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Unsigned_Addition_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Unsigned_Multiplication_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Unsigned_Division_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Unsigned_Subtraction_RegisterA_With_ImmediateB_Into_RegisterC,
    VMOpcode_Unsigned_Addition_RegisterA_With_ImmediateB_Into_RegisterC,
    VMOpcode_Unsigned_Multiplication_RegisterA_With_ImmediateB_Into_RegisterC,
    VMOpcode_Unsigned_Division_RegisterA_With_ImmediateB_Into_RegisterC,
    // ============================================================================= //

    // FLOATING OPERATIONS
    VMOpcode_Floating_Subtraction_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Floating_Addition_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Floating_Multiplication_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Floating_Division_RegisterA_With_RegisterB_Into_RegisterC,
    VMOpcode_Floating_Subtraction_RegisterA_With_ImmediateB_Into_RegisterC,
    VMOpcode_Floating_Addition_RegisterA_With_ImmediateB_Into_RegisterC,
    VMOpcode_Floating_Multiplication_RegisterA_With_ImmediateB_Into_RegisterC,
    VMOpcode_Floating_Division_RegisterA_With_ImmediateB_Into_RegisterC,
    // ============================================================================= //

    VMOpcode_Move_Integer_ImmediateBC_Into_RegisterA,
    VMOpcode_Move_Unsigned_ImmediateBC_Into_RegisterA,
    VMOpcode_Move_Floating_ImmediateBC_Into_RegisterA,

    VMOpcode_Move_64_Integer_ImmediateBC_Into_RegisterA,
    VMOpcode_Move_64_Unsigned_ImmediateBC_Into_RegisterA,
    VMOpcode_Move_64_Floating_ImmediateBC_Into_RegisterA,

    VMOpcode_Compare_Equal_Integer_RegisterA_And_RegisterB,
    VMOpcode_Compare_Greater_Integer_RegisterA_And_RegisterB,
    VMOpcode_Compare_Less_Integer_RegisterA_And_RegisterB,

    VMOpcode_Compare_Equal_Integer_RegisterA_And_ImmediateB,
    VMOpcode_Compare_Greater_Integer_RegisterA_And_ImmediateB,
    VMOpcode_Compare_Less_Integer_RegisterA_And_ImmediateB,

    VMOpcode_If_Flag_Is_Zero_Goto_ImmediateBC,
    VMOpcode_If_Flag_Is_Not_Zero_Goto_ImmediateBC,

    VMOpcode_Bitwise_AND_With_RegisterA_And_RegisterB_Into_RegisterC,
    VMOpcode_Bitwise_OR_With_RegisterA_And_RegisterB_Into_RegisterC,
    VMOpcode_Bitwise_XOR_With_RegisterA_And_RegisterB_Into_RegisterC,
    VMOpcode_Bitwise_NOT_With_RegisterA_Into_RegisterB,
    VMOpcode_Bitwise_ShiftLeft_With_RegisterA_And_RegisterB_Into_RegisterC,
    VMOpcode_Bitwise_ShiftRight_With_RegisterA_And_RegisterB_Into_RegisterC,

    VMOpcode_Bitwise_AND_With_RegisterA_And_ImmediateB_Into_RegisterC,
    VMOpcode_Bitwise_OR_With_RegisterA_And_ImmediateB_Into_RegisterC,
    VMOpcode_Bitwise_XOR_With_RegisterA_And_ImmediateB_Into_RegisterC,
    VMOpcode_Bitwise_NOT_With_ImmediateBC_Into_RegisterA,
    VMOpcode_Bitwise_ShiftLeft_With_RegisterA_And_ImmediateB_Into_RegisterC,
    VMOpcode_Bitwise_ShiftRight_With_RegisterA_And_ImmediateB_Into_RegisterC,

    VMOpcode_If_Compare_Less_Integer_RegisterA_And_ImmediateB_Is_Not_Zero_Goto_ImmediateC,

    VMOpcode_If_Compare_Less_Integer_RegisterA_And_ImmediateB_Is_Zero_Goto_ImmediateC,
    VMOpcode_If_Compare_Less_Integer_RegisterA_And_RegisterB_Is_Zero_Goto_ImmediateC,

    VMOpcode_If_Compare_Greater_Integer_RegisterA_And_RegisterB_Is_Zero_Goto_ImmediateC,
    VMOpcode_If_Compare_Greater_Integer_RegisterA_And_ImmediateB_Is_Zero_Goto_ImmediateC,

    VMOpcode_If_Compare_Equal_Integer_RegisterA_And_ImmediateB_Is_Zero_Goto_ImmediateC,
    VMOpcode_If_Compare_Equal_Integer_RegisterA_And_RegisterB_Is_Zero_Goto_ImmediateC,

    VMOpcode_If_Flag_Is_Not_Zero_Goto_A_Else_Goto_B_Register,
    VMOpcode_If_Flag_Is_Zero_Goto_A_Else_Goto_B_Register,
    VMOpcode_If_Flag_Is_Not_Zero_Goto_A_Else_Goto_B_Immediate,
    VMOpcode_If_Flag_Is_Zero_Goto_A_Else_Goto_B_Immediate,

    VMOpcode_Function_Location,
    VMOpcode_Function_Call,
    VMOpcode_Function_Return,


    VMOpcode_Store_Integer_8_Register,
    VMOpcode_Store_Integer_8_Immediate,
    VMOpcode_Load_Integer_8_Register,
    VMOpcode_Load_Integer_8_Immediate,

    VMOpcode_Store_Integer_16_Register,
    VMOpcode_Store_Integer_16_Immediate,
    VMOpcode_Load_Integer_16_Register,
    VMOpcode_Load_Integer_16_Immediate,

    VMOpcode_Store_Integer_32_Register,
    VMOpcode_Store_Integer_32_Immediate,

    VMOpcode_Load_Integer_32_Register,
    VMOpcode_Load_Integer_32_Immediate,

    VMOpcode_Store_Integer_64_Register,
    VMOpcode_Store_Integer_64_Immediate,
    VMOpcode_Load_Integer_64_Register,
    VMOpcode_Load_Integer_64_Immediate,

    VMOpcode_Increment_Allocator,
    VMOpcode_Decrement_Allocator,

    VMOpcode_Goto_Register,
    VMOpcode_Goto_ImmediateBC,
    VMOpcode_Stop_Program
} InstructionKind;

typedef struct Struct__Program
{
    VMInstr* bytes;
    Dsize size;
} Program;
Program* Program_new(VMInstr* bytes, Dsize size);
void Program_kill(Program* p);

typedef Isize VMRegisterInteger;

typedef Fsize VMRegisterFloating; 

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