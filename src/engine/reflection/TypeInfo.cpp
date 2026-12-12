#include "TypeInfo.hpp"

#include "FieldDescriptor.hpp"
#include "MethodDescriptor.hpp"

#include <stdexcept>
#include <string>

void TypeInfo::checkForCircularDependency() const {
    std::vector<const TypeInfo*> usedClasses;
    usedClasses.push_back(this);

    while (usedClasses.back() != nullptr) {
        bool isAlreadyUsed = false;
        for (size_t i = 0; i < usedClasses.size() - 1; ++i) {
            if (usedClasses.back() == usedClasses[i]) {
                isAlreadyUsed = true;
                break;
            }
        }

        if (isAlreadyUsed) {
            std::string chain;
            for (size_t i = 0; i < usedClasses.size(); ++i) {
                chain += usedClasses[i]->getName();
                if (i < usedClasses.size() - 1) {
                    chain += " -> ";
                }
            }

            throw std::runtime_error("Circular dependency detected: " + chain);
        }

        usedClasses.push_back(usedClasses.back()->base);
    }
}

void TypeInfo::updateFields(const FieldList& baseFields) {
    for (const FieldDescriptor& field : baseFields) {
        if (!hasField(field.attr.name)) fields.push_back(field);
    }
}

void TypeInfo::updateMethods(const MethodList& baseMethods) {
    for (const MethodDescriptor& method : baseMethods) {
        if (!hasMethod(method.attr.name)) methods.push_back(method);
    }
}

void TypeInfo::indexAttributes(
    const FieldList& ownFields, const MethodList& ownMethods
) {
    updateFields(ownFields);
    updateMethods(ownMethods);

    if (base != nullptr) {
        updateFields(base->fields);
        updateMethods(base->methods);
    }
}

TypeInfo::TypeInfo(
    std::string_view name,
    const TypeInfo *base,
    const FieldList& ownFields,
    const MethodList& ownMethods,
    StructuredData::DataNode meta
) : name(name), base(base), meta(std::move(meta)) {
    checkForCircularDependency();
    indexAttributes(ownFields, ownMethods);
}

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

bool TypeInfo::isSubclass(const TypeInfo& other) const  {
    const TypeInfo* current = this;
    while (current != nullptr) {
        if (current->isInstance(other)) return true;
        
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
