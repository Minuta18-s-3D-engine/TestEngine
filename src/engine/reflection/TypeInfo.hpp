#ifndef ENGINE_REFLECTION_TYPEINFO_HPP_
#define ENGINE_REFLECTION_TYPEINFO_HPP_

#include <span>
#include <string_view>

#include "engine/containers/structuredData/DataNode.hpp"

struct FieldInfo;
struct MethodInfo;

class TypeInfo {
public:
    using FieldList = std::span<const FieldInfo>;
    using MethodList = std::span<const MethodInfo>;

private:
    std::string_view name;
    TypeInfo* base;

    FieldList fields;
    MethodList methods;

    StructuredData::DataNode meta;

public:
    TypeInfo() = default;

    [[nodiscard]] std::string_view getName() const;
    [[nodiscard]] const TypeInfo* getBase() const;
    [[nodiscard]] const StructuredData::DataNode& getMeta() const;

    [[nodiscard]] bool isA(const TypeInfo& other) const;

    [[nodiscard]] bool hasField(std::string_view fieldName) const;
    [[nodiscard]] FieldInfo* findField(std::string_view fieldName) const;

    [[nodiscard]] FieldList::const_iterator fieldsBegin() const;
    [[nodiscard]] FieldList::const_iterator fieldsEnd() const;

    [[nodiscard]] bool hasMethod(std::string_view methodName) const;
    [[nodiscard]] MethodInfo* findMethod(std::string_view methodName) const;

    [[nodiscard]] MethodList::const_iterator methodsBegin() const;
    [[nodiscard]] MethodList::const_iterator methodsEnd() const;
};

#endif // ENGINE_REFLECTION_TYPEINFO_HPP_
