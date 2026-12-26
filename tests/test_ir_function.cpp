#include "mira/ir/basic_block.h"
#include "mira/ir/function.h"

#include <cassert>
#include <iostream>

using namespace mira;

namespace {

void test_basic_block() {
    BasicBlock bb_unnamed(0);
    assert(bb_unnamed.id() == 0);
    assert(bb_unnamed.name().empty());
    assert(bb_unnamed.empty());
    assert(bb_unnamed.insts().empty());

    BasicBlock bb(1, "entry");
    assert(bb.id() == 1);
    assert(bb.name() == "entry");
    assert(bb.empty());

    bb.append(0);
    bb.append(5);
    assert(!bb.empty());
    assert(bb.insts().size() == 2);
    assert(bb.insts()[0] == 0);
    assert(bb.insts()[1] == 5);
}

void test_function_params_and_temps() {
    Function main_fn("main", {}, Type::i64());
    assert(main_fn.name() == "main");
    assert(main_fn.return_type() == Type::i64());
    assert(main_fn.params().empty());
    assert(main_fn.temp_count() == 0);

    Function add_fn("add", {Type::i32(), Type::i64()}, Type::i64());
    assert(add_fn.name() == "add");
    assert(add_fn.return_type() == Type::i64());
    assert(add_fn.params().size() == 2);
    assert(add_fn.temp_count() == 2);

    Operand p0 = add_fn.param(0);
    Operand p1 = add_fn.param(1);
    assert(p0.is_temp());
    assert(p0.temp_id() == 0);
    assert(p0.type() == Type::i32());
    assert(p1.is_temp());
    assert(p1.temp_id() == 1);
    assert(p1.type() == Type::i64());

    Operand t2 = add_fn.new_temp(Type::i64());
    assert(t2.is_temp());
    assert(t2.temp_id() == 2);
    assert(t2.type() == Type::i64());
    assert(add_fn.temp_count() == 3);
}

void test_function_blocks_and_insts() {
    Function fn("max", {Type::i32(), Type::i32()}, Type::i32());

    BlockID entry = fn.create_block("entry");
    BlockID then_bb = fn.create_block("then");
    BlockID else_bb = fn.create_block();

    assert(entry == 0);
    assert(then_bb == 1);
    assert(else_bb == 2);
    assert(fn.blocks().size() == 3);
    assert(fn.block(entry).name() == "entry");
    assert(fn.block(then_bb).name() == "then");
    assert(fn.block(else_bb).name().empty());

    // Empty block has no terminator.
    assert(!fn.block_has_terminator(entry));
    assert(!fn.block_has_terminator(then_bb));
    assert(!fn.block_has_terminator(else_bb));

    Operand a = fn.param(0);
    Operand b = fn.param(1);
    Operand cond = fn.new_temp(Type::i8());

    InstID cmp_id = fn.append_inst(entry, Instruction{
                                              .op_ = Instruction::Opcode::SLt,
                                              .dst_ = cond,
                                              .src1_ = a,
                                              .src2_ = b,
                                          });
    assert(cmp_id == 0);
    assert(!fn.block_has_terminator(entry));

    InstID br_id = fn.append_inst(entry, Instruction{
                                             .op_ = Instruction::Opcode::Br,
                                             .src1_ = cond,
                                             .src2_ = Operand::block(then_bb),
                                             .src3_ = Operand::block(else_bb),
                                         });
    assert(br_id == 1);
    assert(fn.block_has_terminator(entry));
    assert(fn.block(entry).insts().size() == 2);
    assert(fn.block(entry).insts()[0] == cmp_id);
    assert(fn.block(entry).insts()[1] == br_id);

    InstID ret_then = fn.append_inst(then_bb, Instruction{
                                                  .op_ = Instruction::Opcode::Ret,
                                                  .src1_ = b,
                                              });
    InstID ret_else = fn.append_inst(else_bb, Instruction{
                                                  .op_ = Instruction::Opcode::Ret,
                                                  .src1_ = a,
                                              });
    assert(fn.block_has_terminator(then_bb));
    assert(fn.block_has_terminator(else_bb));

    // Verify const access and in-place mutation through inst(InstID).
    const Function &cfn = fn;
    assert(cfn.inst(ret_then).op_ == Instruction::Opcode::Ret);
    assert(cfn.inst(ret_then).src1_.temp_id() == b.temp_id());
    assert(cfn.inst(ret_else).src1_.temp_id() == a.temp_id());

    fn.inst(ret_else).src1_ = Operand::imm(0, Type::i32());
    assert(cfn.inst(ret_else).src1_.is_imm());
    assert(cfn.inst(ret_else).src1_.imm_value() == 0);

    // create_inst allocates in the pool without attaching to a block.
    InstID detached = fn.create_inst(Instruction{
        .op_ = Instruction::Opcode::Mov,
        .dst_ = fn.new_temp(Type::i32()),
        .src1_ = Operand::imm(99, Type::i32()),
    });
    assert(detached == 4);
    assert(fn.inst(detached).op_ == Instruction::Opcode::Mov);
    assert(fn.block(entry).insts().size() == 2);
}

} // namespace

int main() {
    test_basic_block();
    test_function_params_and_temps();
    test_function_blocks_and_insts();
    std::cout << "All IR function tests passed." << std::endl;
    return 0;
}
