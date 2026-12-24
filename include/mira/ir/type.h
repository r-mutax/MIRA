#ifndef MIRA_IR_TYPE_H
#define MIRA_IR_TYPE_H

#include <cstdint>

namespace mira {

class Type {
public:
    enum class Kind : uint8_t { Void, I8, I16, I32, I64, PTR };

    constexpr Type() : kind_(Kind::Void) {}
    constexpr explicit Type(Kind kind) : kind_(kind) {}

    static constexpr Type void_t() { return Type(Kind::Void); }
    static constexpr Type i8() { return Type(Kind::I8); }
    static constexpr Type i16() { return Type(Kind::I16); }
    static constexpr Type i32() { return Type(Kind::I32); }
    static constexpr Type i64() { return Type(Kind::I64); }
    static constexpr Type ptr() { return Type(Kind::PTR); }

    constexpr Kind kind() const { return kind_; }
    constexpr uint32_t bitwidth() const {
        switch (kind_) {
            case Kind::Void:
                return 0;
            case Kind::I8:
                return 8;
            case Kind::I16:
                return 16;
            case Kind::I32:
                return 32;
            case Kind::I64:
                return 64;
            case Kind::PTR:
                return 64;
        }
        return 0;
    }

    constexpr uint32_t bytes() const { return bitwidth() / 8; }

    constexpr bool is_int() const {
        switch (kind_) {
            case Kind::I8:
            case Kind::I16:
            case Kind::I32:
            case Kind::I64:
                return true;
            default:
                return false;
        }
    }
    constexpr bool is_ptr() const { return kind_ == Kind::PTR; }
    constexpr bool is_void() const { return kind_ == Kind::Void; }

    constexpr bool operator==(const Type &other) const {
        return kind_ == other.kind_;
    }
    constexpr bool operator!=(const Type &other) const {
        return !(*this == other);
    }

private:
    Kind kind_;
};

} // namespace mira

#endif // MIRA_IR_TYPE_H