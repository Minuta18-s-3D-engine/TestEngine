#ifndef ENGINE_REFLECTION_ATTRIBUTEDESCRIPTOR_HPP_
#define ENGINE_REFLECTION_ATTRIBUTEDESCRIPTOR_HPP_

#include <string_view>

#include "engine/containers/structuredData/DataNode.hpp"

class TypeInfo;

enum class AccessLevel {
    PUBLIC,
    PROTECTED,
    PRIVATE
};

struct AttributeDescriptor {
    std::string_view name;
    AccessLevel access = AccessLevel::PRIVATE;
    StructuredData::DataNode meta;
    const TypeInfo* ownerType = nullptr;
};

#endif // ENGINE_REFLECTION_ATTRIBUTEDESCRIPTOR_HPP_
