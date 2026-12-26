#ifndef MIRA_IR_FUNCTION_H
#define MIRA_IR_FUNCTION_H

#include "mira/ir/basic_block.h"
#include "mira/ir/ids.h"
#include "mira/ir/instruction.h"
#include "mira/ir/operand.h"
#include "mira/ir/type.h"
#include <cstdint>
#include <string>
#include <vector>

namespace mira {

class Function {
    std::string name_;
    std::vector<BasicBlock> blocks_;
    std::vector<Operand> params_;
    Type return_type_;
    TempID next_temp_id_ = 0;
    std::vector<Instruction> inst_pool_;

public:
    Function(std::string name, std::vector<Type> param_types, Type return_type)
        : name_(std::move(name)), return_type_(return_type) {
        for (auto &it : param_types) {
            params_.emplace_back(new_temp(it));
        }
    }
    const std::string &name() const { return name_; }
    const std::vector<BasicBlock> &blocks() const { return blocks_; }
    const std::vector<Operand> &params() const { return params_; }
    Type return_type() const { return return_type_; }
    InstID create_inst(Instruction inst) {
        InstID id = static_cast<InstID>(inst_pool_.size());
        inst_pool_.push_back(std::move(inst));
        return id;
    }
    InstID append_inst(BlockID bb_id, Instruction inst) {
        InstID id = create_inst(std::move(inst));
        blocks_[bb_id].append(id);
        return id;
    }
    bool block_has_terminator(BlockID bb_id) const {
        const auto &insts = blocks_[bb_id].insts();
        if (insts.empty()) {
            return false;
        }
        return inst_pool_[insts.back()].is_terminator();
    }
    BlockID create_block(std::string name = "") {
        BlockID bid = static_cast<BlockID>(blocks_.size());
        blocks_.emplace_back(bid, std::move(name));
        return bid;
    }
    const BasicBlock &block(BlockID id) const { return blocks_[id]; }
    BasicBlock &block(BlockID id) { return blocks_[id]; }

    const Instruction &inst(InstID id) const { return inst_pool_[id]; }
    Instruction &inst(InstID id) { return inst_pool_[id]; }

    Operand new_temp(Type ty) { return Operand::temp(next_temp_id_++, ty); }
    TempID temp_count() const { return next_temp_id_; }

    Operand param(size_t index) const { return params_[index]; }
};

} // namespace mira
#endif // MIRA_IR_FUNCTION_H