#ifndef ENGINE_REFLECTION_TYPEOF_HPP_
#define ENGINE_REFLECTION_TYPEOF_HPP_

#include <type_traits>

class TypeInfo;

template <typename T, typename Enable = void>
struct TypeTraits {
    static constexpr bool isReflected = false;

    [[nodiscard]] static const TypeInfo* getTypeInfo() noexcept {
        return nullptr;
    }
};

template <typename T>
inline constexpr bool isReflected_v = TypeTraits<std::remove_cv_t<
    std::remove_reference_t<T>>>::isReflected;

template <typename T>
[[nodiscard]] inline const TypeInfo* typeOf() noexcept {
    using CleanT = std::remove_cv_t<std::remove_reference_t<T>>;
    return TypeTraits<CleanT>::getTypeInfo();
}

#endif // ENGINE_REFLECTION_TYPEOF_HPP_
