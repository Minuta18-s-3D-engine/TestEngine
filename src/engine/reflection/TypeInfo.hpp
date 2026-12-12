#ifndef ENGINE_REFLECTION_TYPEINFO_HPP_
#define ENGINE_REFLECTION_TYPEINFO_HPP_

#include <vector>
#include <string_view>

#include "engine/containers/structuredData/DataNode.hpp"

struct FieldDescriptor;
struct MethodDescriptor;

class TypeInfo {
public:
    using FieldList = std::vector<FieldDescriptor>;
    using MethodList = std::vector<MethodDescriptor>;

private:
    std::string_view name;
    const TypeInfo* base;

    FieldList fields;
    MethodList methods;

    StructuredData::DataNode meta;

    void checkForCircularDependency() const;

    void updateFields(const FieldList& baseFields);
    void updateMethods(const MethodList& baseMethods);

    void indexAttributes(
        const FieldList& ownFields, const MethodList& ownMethods
    );

public:
    TypeInfo(
        std::string_view name,
        const TypeInfo* base,
        const FieldList& ownFields,
        const MethodList& ownMethods,
        StructuredData::DataNode meta
    );

    [[nodiscard]] std::string_view getName() const;
    [[nodiscard]] const TypeInfo* getBase() const;
    [[nodiscard]] const StructuredData::DataNode& getMeta() const;

    [[nodiscard]] bool isInstance(const TypeInfo& other) const;
    [[nodiscard]] bool isSubclass(const TypeInfo& other) const;

    [[nodiscard]] bool hasField(std::string_view fieldName) const;
    [[nodiscard]] const FieldDescriptor* findField(
        std::string_view fieldName) const;

    [[nodiscard]] FieldList::const_iterator fieldsBegin() const;
    [[nodiscard]] FieldList::const_iterator fieldsEnd() const;

    [[nodiscard]] bool hasMethod(std::string_view methodName) const;
    [[nodiscard]] const MethodDescriptor* findMethod(
        std::string_view methodName) const;

    [[nodiscard]] MethodList::const_iterator methodsBegin() const;
    [[nodiscard]] MethodList::const_iterator methodsEnd() const;
};

#endif // ENGINE_REFLECTION_TYPEINFO_HPP_
