#ifndef MIRA_IR_BASIC_BLOCK_H
#define MIRA_IR_BASIC_BLOCK_H
#include "mira/ir/ids.h"
#include <string>
#include <vector>

namespace mira {

class BasicBlock {
    BlockID id_;
    std::string name_ = "";
    std::vector<InstID> insts_;

public:
    BasicBlock(BlockID id, std::string name = "")
        : id_(id), name_(std::move(name)) {}
    BlockID id() const { return id_; }
    std::string_view name() const { return name_; }
    const std::vector<InstID> &insts() const { return insts_; }

    void append(InstID inst_id) { insts_.push_back(inst_id); }
    bool empty() const { return insts_.empty(); }
};

} // namespace mira

#endif
