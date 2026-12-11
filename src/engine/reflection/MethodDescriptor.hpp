#ifndef ENGINE_REFLECTION_METHODDESCRIPTOR_HPP_
#define ENGINE_REFLECTION_METHODDESCRIPTOR_HPP_

#include <string_view>

#include "FieldDescriptor.hpp"

class TypeInfo;

struct MethodDescriptor {
    std::string_view name;
    AccessLevel access = AccessLevel::PRIVATE;
    bool isConst = false;
    bool isStatic = false;
    StructuredData::DataNode meta;
    const TypeInfo* ownerType = nullptr;
};

#endif // ENGINE_REFLECTION_METHODDESCRIPTOR_HPP_
