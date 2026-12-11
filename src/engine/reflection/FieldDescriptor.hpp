#ifndef ENGINE_REFLECTION_FIELDDESCRIPTOR_HPP_
#define ENGINE_REFLECTION_FIELDDESCRIPTOR_HPP_

#include <string_view>
#include <type_traits>

#include "engine/containers/structuredData/DataNode.hpp"

class TypeInfo;

enum class AccessLevel {
    PUBLIC,
    PROTECTED,
    PRIVATE
};

struct FieldDescriptor {
    using TypeGetter = const TypeInfo* (*)() noexcept;
    using ConstPtrGetter = const void* (*)(const void* instance) noexcept;
    using MutPtrGetter = void* (*)(void* instance) noexcept;

    std::string_view name;
    AccessLevel access = AccessLevel::PRIVATE;
    bool isConst = true;
    StructuredData::DataNode meta;
    const TypeInfo* ownerType = nullptr;

    TypeGetter typeGetter = nullptr;
    ConstPtrGetter constPtrGetter = nullptr;
    MutPtrGetter mutPtrGetter = nullptr;

    [[nodiscard]] const TypeInfo* getValueType() const noexcept;
    [[nodiscard]] bool isWritable() const noexcept;

    [[nodiscard]] const void* getConstPtr(const void* instance) const noexcept;
    [[nodiscard]] void* getMutPtr(void* instance) const noexcept;

    template <auto MemberPtr>
    [[nodiscard]] static FieldDescriptor bind(
        std::string_view name,
        const TypeInfo* owner,
        TypeGetter valueTypeFn,
        AccessLevel fieldAccess = AccessLevel::PRIVATE,
        StructuredData::DataNode fieldData = {}
    ) noexcept;

private:
    template <typename T>
    struct MemberPointerTraits;

    template <typename ClassT, typename FieldT>
    struct MemberPointerTraits<FieldT ClassT::*> {
        using ClassType = ClassT;
        using FieldType = FieldT;
    };
};

template<auto MemberPtr>
FieldDescriptor FieldDescriptor::bind(
    const std::string_view name,
    const TypeInfo *owner,
    const TypeGetter valueTypeFn,
    const AccessLevel fieldAccess,
    StructuredData::DataNode fieldData
) noexcept {
    using Traits = MemberPointerTraits<decltype(MemberPtr)>;
    using ClassT = Traits::ClassType;
    using FieldT = Traits::FieldType;

    FieldDescriptor desc;
    desc.name = name;
    desc.access = fieldAccess;
    desc.isConst = std::is_const_v<FieldT>;
    desc.meta = std::move(fieldData);
    desc.ownerType = owner;
    desc.typeGetter = valueTypeFn;

    desc.constPtrGetter = [](const void* instance) noexcept -> const void* {
        if (instance == nullptr) return nullptr;

        const auto* typed = static_cast<const ClassT*>(instance);
        return &(typed->*MemberPtr);
    };

    if constexpr (std::is_const_v<FieldT>) {
        return desc;
    }

    desc.mutPtrGetter = [](void* instance) noexcept -> void* {
        if (instance == nullptr) return nullptr;

        auto* typed = static_cast<ClassT*>(instance);
        return &(typed->*MemberPtr);
    };

    return desc;
}

#endif // ENGINE_REFLECTION_FIELDDESCRIPTOR_HPP_
