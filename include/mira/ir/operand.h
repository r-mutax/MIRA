#ifndef MIRA_IR_OPERAND_H
#define MIRA_IR_OPERAND_H

#include "ids.h"
#include "type.h"

#include <cassert>
#include <string>
#include <string_view>
#include <utility>
#include <variant>

namespace mira {

class Operand {
public:
    enum class Kind {
        None,
        Temp,
        Imm,
        Func,
        Block,
    };

    Operand() : kind_(Kind::None), type_(Type::void_t()) {}

    static Operand none() { return Operand(); }
    static Operand temp(TempID id, Type type) {
        return Operand(Kind::Temp, type, TempData{id});
    }
    static Operand imm(int64_t val, Type type) {
        return Operand(Kind::Imm, type, ImmData{val});
    }
    static Operand func(std::string name) {
        return Operand(Kind::Func, Type::void_t(), FuncData{std::move(name)});
    }
    static Operand block(BlockID id) {
        return Operand(Kind::Block, Type::void_t(), BlockData{id});
    }

    bool is_none() const { return kind_ == Kind::None; }
    bool is_temp() const { return kind_ == Kind::Temp; }
    bool is_imm() const { return kind_ == Kind::Imm; }
    bool is_func() const { return kind_ == Kind::Func; }
    bool is_block() const { return kind_ == Kind::Block; }

    TempID temp_id() const {
        assert(is_temp());
        return std::get<TempData>(data_).id;
    }
    int64_t imm_value() const {
        assert(is_imm());
        return std::get<ImmData>(data_).value;
    }
    std::string_view func_name() const {
        assert(is_func());
        return std::get<FuncData>(data_).name;
    }
    BlockID block_id() const {
        assert(is_block());
        return std::get<BlockData>(data_).id;
    }

    Kind kind() const { return kind_; }
    Type type() const { return type_; }

private:
    struct TempData {
        TempID id;
    };
    struct ImmData {
        int64_t value;
    };
    struct FuncData {
        std::string name;
    };
    struct BlockData {
        BlockID id;
    };

    using Data =
        std::variant<std::monostate, TempData, ImmData, FuncData, BlockData>;

    Operand(Kind kind, Type type, Data data)
        : kind_(kind), type_(type), data_(std::move(data)) {}

    Kind kind_;
    Type type_;
    Data data_ = std::monostate{};
};

} // namespace mira

#endif // MIRA_IR_OPERAND_H