#ifndef ENGINE_REFLECTION_CLASSDB_HPP_
#define ENGINE_REFLECTION_CLASSDB_HPP_

#include <unordered_map>
#include <string_view>

class TypeInfo;

class ClassDB {
public:
    using TypeInfoMap = std::unordered_map<std::string_view, const TypeInfo*>;

private:
    TypeInfoMap byName;

public:
    ClassDB() = default;

    TypeInfo* registerOrGet(const TypeInfo* info);

    [[nodiscard]] const TypeInfo* getByName(std::string_view name) const;

    [[nodiscard]] bool contains(std::string_view name) const;
    [[nodiscard]] size_t size() const;

    [[nodiscard]] TypeInfoMap::iterator begin() const;
    [[nodiscard]] TypeInfoMap::iterator end() const;
};

#endif // ENGINE_REFLECTION_CLASSDB_HPP_
