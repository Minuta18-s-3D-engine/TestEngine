#include "FieldDescriptor.hpp"

const TypeInfo *FieldDescriptor::getValueType() const noexcept {
    return (typeGetter != nullptr) ? typeGetter() : nullptr;
}

bool FieldDescriptor::isWritable() const noexcept {
    return !isConst && (mutPtrGetter != nullptr);
}

const void *FieldDescriptor::getConstPtr(const void *instance) const noexcept {
    if (instance == nullptr || constPtrGetter == nullptr) {
        return nullptr;
    }
    return constPtrGetter(instance);
}

void *FieldDescriptor::getMutPtr(void *instance) const noexcept {
    if (!isWritable() || instance == nullptr || mutPtrGetter == nullptr) {
        return nullptr;
    }
    return mutPtrGetter(instance);
}
