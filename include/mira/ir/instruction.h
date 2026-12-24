#ifndef MIRA_IR_INSTRUCTION_H
#define MIRA_IR_INSTRUCTION_H

#include "operand.h"
#include <cstdint>
#include <vector>

namespace mira {

class Instruction {
public:
    enum class Opcode : uint8_t {
        // Moving data
        Mov,
        Sext,
        Zext,
        Trunc,

        // Arithmetic operations
        Add,
        Sub,
        Mul,
        SDiv,
        UDiv,
        SRem,
        URem,
        Neg,

        // Logical operations
        And,
        Or,
        Xor,
        BNot,
        Not,
        Shl,
        Shr,
        Sar,

        // Comparison operations
        Eq,
        Ne,
        SLt,
        SLe,
        ULt,
        ULe,

        // Memory operations
        Alloca,
        Load,
        Store,

        // Calling operations
        Call,

        // Branching operations
        Jmp,
        Br,
        Ret,

    };

    Opcode op_ = Opcode::Mov;
    Operand dst_;

    Operand src1_, src2_, src3_;
    std::vector<Operand> args_;
    uint32_t alloc_size_ = 0;
    uint32_t alloc_align_ = 1;

    bool is_terminator() const {
        switch (op_) {
            case Opcode::Jmp:
            case Opcode::Br:
            case Opcode::Ret:
                return true;
            default:
                return false;
        }
    }

    bool has_dst() const { return !dst_.is_none(); }
};

} // namespace mira

#endif // MIRA_IR_INSTRUCTION_H