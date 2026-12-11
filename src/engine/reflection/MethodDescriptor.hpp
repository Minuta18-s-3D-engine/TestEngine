#ifndef ENGINE_REFLECTION_METHODDESCRIPTOR_HPP_
#define ENGINE_REFLECTION_METHODDESCRIPTOR_HPP_

#include "AttributeDescriptor.hpp"

class TypeInfo;

struct MethodDescriptor {
    AttributeDescriptor attr;
    bool isConst = false;
    bool isStatic = false;
};

#endif // ENGINE_REFLECTION_METHODDESCRIPTOR_HPP_
