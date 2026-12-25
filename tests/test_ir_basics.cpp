#include "mira/ir/ids.h"
#include "mira/ir/instruction.h"
#include "mira/ir/operand.h"
#include "mira/ir/type.h"

#include <cassert>
#include <iostream>
#include <type_traits>

using namespace mira;

namespace {

void test_ids() {
    static_assert(std::is_same_v<BlockID, uint32_t>);
    static_assert(std::is_same_v<InstID, uint32_t>);
    static_assert(std::is_same_v<TempID, uint32_t>);
}

void test_type() {
    static_assert(Type::void_t().is_void());
    static_assert(!Type::void_t().is_int());
    static_assert(!Type::void_t().is_ptr());
    static_assert(Type::void_t().bitwidth() == 0);
    static_assert(Type::void_t().bytes() == 0);

    static_assert(Type::i8().is_int());
    static_assert(Type::i8().bitwidth() == 8);
    static_assert(Type::i8().bytes() == 1);

    static_assert(Type::i16().is_int());
    static_assert(Type::i16().bitwidth() == 16);
    static_assert(Type::i16().bytes() == 2);

    static_assert(Type::i32().is_int());
    static_assert(Type::i32().bitwidth() == 32);
    static_assert(Type::i32().bytes() == 4);

    static_assert(Type::i64().is_int());
    static_assert(Type::i64().bitwidth() == 64);
    static_assert(Type::i64().bytes() == 8);

    static_assert(Type::ptr().is_ptr());
    static_assert(!Type::ptr().is_int());
    static_assert(!Type::ptr().is_void());
    static_assert(Type::ptr().bitwidth() == 64);
    static_assert(Type::ptr().bytes() == 8);

    static_assert(Type() == Type::void_t());
    static_assert(Type::i32() == Type(Type::Kind::I32));
    static_assert(Type::i32() != Type::i64());
    static_assert(sizeof(Type) == 1);
}

void test_operand() {
    Operand def;
    assert(def.is_none());
    assert(def.type().is_void());

    Operand none = Operand::none();
    assert(none.is_none());
    assert(!none.is_temp());
    assert(none.type() == Type::void_t());

    Operand t = Operand::temp(7, Type::i32());
    assert(t.is_temp());
    assert(t.temp_id() == 7);
    assert(t.type() == Type::i32());

    Operand imm = Operand::imm(-42, Type::i64());
    assert(imm.is_imm());
    assert(imm.imm_value() == -42);
    assert(imm.type() == Type::i64());

    Operand fn = Operand::func("main");
    assert(fn.is_func());
    assert(fn.func_name() == "main");
    assert(fn.type().is_void());

    Operand bb = Operand::block(3);
    assert(bb.is_block());
    assert(bb.block_id() == 3);
    assert(bb.type().is_void());
}

void test_instruction() {
    Instruction def;
    assert(def.op_ == Instruction::Opcode::Mov);
    assert(!def.has_dst());
    assert(!def.is_terminator());

    Instruction add{
        .op_ = Instruction::Opcode::Add,
        .dst_ = Operand::temp(2, Type::i32()),
        .src1_ = Operand::temp(0, Type::i32()),
        .src2_ = Operand::imm(10, Type::i32()),
    };
    assert(add.has_dst());
    assert(!add.is_terminator());
    assert(add.dst_.temp_id() == 2);
    assert(add.src2_.imm_value() == 10);

    Instruction sext{
        .op_ = Instruction::Opcode::Sext,
        .dst_ = Operand::temp(3, Type::i64()),
        .src1_ = Operand::temp(2, Type::i32()),
    };
    assert(sext.has_dst());
    assert(!sext.is_terminator());

    Instruction alloca_inst{
        .op_ = Instruction::Opcode::Alloca,
        .dst_ = Operand::temp(4, Type::ptr()),
        .alloc_size_ = 16,
        .alloc_align_ = 8,
    };
    assert(alloca_inst.has_dst());
    assert(alloca_inst.dst_.type().is_ptr());
    assert(alloca_inst.alloc_size_ == 16);
    assert(alloca_inst.alloc_align_ == 8);

    Instruction store{
        .op_ = Instruction::Opcode::Store,
        .dst_ = Operand::none(),
        .src1_ = Operand::imm(42, Type::i32()),
        .src2_ = Operand::temp(4, Type::ptr()),
    };
    assert(!store.has_dst());
    assert(!store.is_terminator());

    Instruction call{
        .op_ = Instruction::Opcode::Call,
        .dst_ = Operand::temp(5, Type::i64()),
        .src1_ = Operand::func("add"),
        .args_ = {Operand::imm(1, Type::i64()), Operand::imm(2, Type::i64())},
    };
    assert(call.has_dst());
    assert(!call.is_terminator());
    assert(call.args_.size() == 2);

    Instruction jmp{
        .op_ = Instruction::Opcode::Jmp,
        .src1_ = Operand::block(1),
    };
    assert(!jmp.has_dst());
    assert(jmp.is_terminator());

    Instruction br{
        .op_ = Instruction::Opcode::Br,
        .src1_ = Operand::temp(0, Type::i8()),
        .src2_ = Operand::block(1),
        .src3_ = Operand::block(2),
    };
    assert(!br.has_dst());
    assert(br.is_terminator());

    Instruction ret{
        .op_ = Instruction::Opcode::Ret,
        .src1_ = Operand::imm(42, Type::i64()),
    };
    assert(!ret.has_dst());
    assert(ret.is_terminator());
}

} // namespace

int main() {
    test_ids();
    test_type();
    test_operand();
    test_instruction();
    std::cout << "All IR basic tests passed." << std::endl;
    return 0;
}
