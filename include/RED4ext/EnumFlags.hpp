#pragma once

#include <type_traits>

namespace RED4ext
{
template<typename T>
concept Enum = std::is_enum_v<T>;

template<Enum T>
class Flags
{
public:
    using EnumType = T;
    using ValueType = std::underlying_type_t<T>;

    constexpr Flags() noexcept = default;

    constexpr Flags(EnumType aValue) noexcept
        : value(static_cast<ValueType>(aValue))
    {
    }

    explicit constexpr Flags(ValueType aValue) noexcept
        : value(aValue)
    {
    }

    constexpr Flags(const Flags&) noexcept = default;
    constexpr Flags(Flags&&) noexcept = default;

    constexpr Flags& operator=(const Flags&) noexcept = default;
    constexpr Flags& operator=(Flags&&) noexcept = default;
    constexpr Flags& operator=(ValueType) = delete;

    explicit constexpr operator EnumType() const noexcept
    {
        return static_cast<EnumType>(value);
    }

    constexpr operator ValueType() const noexcept
    {
        return value;
    }

    constexpr operator bool() const noexcept
    {
        return value;
    }

    constexpr bool operator==(Flags aRhs) noexcept
    {
        return value == aRhs.value;
    }

    constexpr bool operator!=(Flags aRhs) noexcept
    {
        return value != aRhs.value;
    }

    constexpr Flags operator~() const noexcept
    {
        return Flags(~value);
    }

    friend constexpr Flags operator|(Flags aLhs, Flags aRhs) noexcept
    {
        return Flags(aLhs.value | aRhs.value);
    }

    friend constexpr Flags operator&(Flags aLhs, Flags aRhs) noexcept
    {
        return Flags(aLhs.value & aRhs.value);
    }

    friend constexpr Flags operator^(Flags aLhs, Flags aRhs) noexcept
    {
        return Flags(aLhs.value ^ aRhs.value);
    }

    constexpr Flags& operator|=(Flags aRhs) noexcept
    {
        value |= aRhs.value;
        return *this;
    }

    constexpr Flags& operator&=(Flags aRhs) noexcept
    {
        value &= aRhs.value;
        return *this;
    }

    constexpr Flags& operator^=(Flags aRhs) noexcept
    {
        value ^= aRhs.value;
        return *this;
    }

    [[nodiscard]] constexpr bool Has(EnumType aFlag) const noexcept
    {
        const auto flag = static_cast<ValueType>(aFlag);
        return (value & flag) == flag;
    }

    [[nodiscard]] constexpr bool Has(Flags aFlags) const noexcept
    {
        return (value & aFlags.value) == aFlags.value;
    }

    constexpr Flags& Set(EnumType aFlag) noexcept
    {
        value |= static_cast<ValueType>(aFlag);
        return *this;
    }

    constexpr Flags& Set(Flags aFlags) noexcept
    {
        value |= aFlags.value;
        return *this;
    }

    constexpr Flags& Clear(EnumType aFlag) noexcept
    {
        value &= ~static_cast<ValueType>(aFlag);
        return *this;
    }

    constexpr Flags& Clear(Flags aFlags) noexcept
    {
        value &= ~aFlags.value;
        return *this;
    }

private:
    ValueType value{0};
};

#define RED4EXT_DEFINE_ENUM_FLAGS(T)                                                                                   \
    constexpr Flags<T> operator|(T aLhs, T aRhs) noexcept                                                              \
    {                                                                                                                  \
        return Flags(aLhs) | Flags(aRhs);                                                                              \
    }                                                                                                                  \
    constexpr Flags<T> operator&(T aLhs, T aRhs) noexcept                                                              \
    {                                                                                                                  \
        return Flags(aLhs) & Flags(aRhs);                                                                              \
    }                                                                                                                  \
    constexpr Flags<T> operator^(T aLhs, T aRhs) noexcept                                                              \
    {                                                                                                                  \
        return Flags(aLhs) ^ Flags(aRhs);                                                                              \
    }                                                                                                                  \
    constexpr Flags<T> operator~(T aValue) noexcept                                                                    \
    {                                                                                                                  \
        return ~Flags(aValue);                                                                                         \
    }
} // namespace RED4ext
