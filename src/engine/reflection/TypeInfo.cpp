#include "TypeInfo.hpp"

#include "FieldDescriptor.hpp"
#include "MethodDescriptor.hpp"

std::string_view TypeInfo::getName() const {
    return name;
}

const TypeInfo* TypeInfo::getBase() const {
    return base;
}

const StructuredData::DataNode& TypeInfo::getMeta() const {
    return meta;
}

bool TypeInfo::isInstance(const TypeInfo& other) const {
    return (this == &other);
}

bool TypeInfo::isSubclass(const TypeInfo& other) const {
    const TypeInfo* current = this;
    while (current != nullptr) {
        if (isInstance(other)) return true;
        current = current->getBase();
    }

    return false;
}

bool TypeInfo::hasField(const std::string_view fieldName) const {
    return findField(fieldName) != nullptr;
}

const FieldDescriptor* TypeInfo::findField(
    const std::string_view fieldName
) const {
    for (const auto& field : fields) {
        if (field.attr.name == fieldName) return &field;
    }

    return nullptr;
}

TypeInfo::FieldList::const_iterator TypeInfo::fieldsBegin() const {
    return fields.begin();
}

TypeInfo::FieldList::const_iterator TypeInfo::fieldsEnd() const {
    return fields.end();
}

bool TypeInfo::hasMethod(std::string_view methodName) const {
    return findMethod(methodName) != nullptr;
}

const MethodDescriptor* TypeInfo::findMethod(
    std::string_view methodName
) const {
    for (const auto& method : methods) {
        if (method.attr.name == methodName) return &method;
    }

    return nullptr;
}

TypeInfo::MethodList::const_iterator TypeInfo::methodsBegin() const {
    return methods.begin();
}

TypeInfo::MethodList::const_iterator TypeInfo::methodsEnd() const {
    return methods.end();
}
