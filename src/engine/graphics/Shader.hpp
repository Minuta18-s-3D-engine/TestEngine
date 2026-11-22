#ifndef ENGINE_GRAPHICS_SHADER_H_
#define ENGINE_GRAPHICS_SHADER_H_

#include "glm/glm.hpp"
#include <glad/glad.h>

#include <string>
#include <unordered_map>
#include <memory>

#include "ShaderMeta.hpp"

class ShaderLayout;

class Shader final {
    const uint32_t ERROR_BUFFER_SIZE = 4096;
    const uint32_t NO_SHADER = 0;

    uint32_t glId = NO_SHADER;
    std::unique_ptr<ShaderLayout> layout;

    std::unordered_map<std::string, GLint> uniformLocations;

    GLint getUniformLocation(const std::string& name);
    uint32_t compileStage(GLenum stage, const std::string& source) const;
public:
    explicit Shader(
        const ShaderMeta::ShaderSources& sources,
        ShaderLayout&& layout_
    );

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    ~Shader();

    void use() const;

    void setUniform1i(const std::string& name, int32_t value);
    void setUniform1ui(const std::string& name, uint32_t value);
    void setUniform1f(const std::string& name, float value);
    void setUniform1b(const std::string& name, bool value);
    void setUniform2f(const std::string& name, const glm::vec2& value);
    void setUniform2i(const std::string& name, const glm::ivec2& value);
    void setUniform2ui(const std::string& name, const glm::uvec2& value);
    void setUniform3f(const std::string& name, const glm::vec3& value);
    void setUniform3i(const std::string& name, const glm::ivec3& value);
    void setUniform3ui(const std::string& name, const glm::uvec3& value);
    void setUniform4f(const std::string& name, const glm::vec4& value);
    void setUniform4i(const std::string& name, const glm::ivec4& value);
    void setUniform4ui(const std::string& name, const glm::uvec4& value);
    void setUniform2fv(const std::string& name, const glm::mat2& value);
    void setUniform3fv(const std::string& name, const glm::mat3& value);
    void setUniform4fv(const std::string& name, const glm::mat4& value);

    [[nodiscard]] uint32_t getGlId() const { return glId; }
    const ShaderLayout& getLayout() const { return *layout; }
};


#endif // ENGINE_GRAPHICS_SHADER_H_
