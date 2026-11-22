#ifndef ENGINE_GRAPHICS_SHADER_H_
#define ENGINE_GRAPHICS_SHADER_H_

#include "glm/glm.hpp"
#include <glad/glad.h>

#include <string>
#include <unordered_map>
#include <memory>

#include "ShaderPropertyTypes.hpp"
#include "engine/resource/Resource.hpp"
#include "ShaderLayout.hpp"

class ShaderCodeGenerator;

class Shader final : public Resource {
public:
    enum class ShaderType {
        VERTEX, FRAGMENT, COMPUTE
    };

    struct PropertyEntry {
        shader_layout::PropertyType type;
        GENERATE_SERIALIZATION(PropertyEntry, SERIALIZE_FIELD(type))
    };

    struct SamplerEntry {
        shader_layout::SamplerType type;
        GENERATE_SERIALIZATION(SamplerEntry, SERIALIZE_FIELD(type));
    };

    struct CodeGeneration {
        std::variant<bool, std::string> generateUnpack = "default";

        GENERATE_SERIALIZATION(CodeGeneration,
            SERIALIZE_FIELD_DEFAULT(generateUnpack,
                std::variant<bool, std::string>("default"))
        )
    };

    using ShaderPaths = std::map<ShaderType, VirtualPath>;

private:
    static ShaderCodeGenerator generator;

    const uint32_t ERROR_BUFFER_SIZE = 4096;
    const uint32_t NO_SHADER = 0;

    ShaderPaths sourcesPaths;
    CodeGeneration codeGenerationParams;

    uint32_t glId = NO_SHADER;
    ShaderLayout layout;
    std::unordered_map<std::string, GLint> uniformLocations;

    explicit Shader(const VirtualPath& path);

    [[nodiscard]] GLint getUniformLocation(const std::string& name);
    [[nodiscard]] uint32_t compileStage(
        GLenum stage, const std::string& source) const;

    [[nodiscard]] bool shouldGenerateUnpack(ShaderType stageType) const;
    [[nodiscard]] std::string generateShaderSource(
        const VirtualPath& path, ShaderType stageType
    ) const;

    void linkProgram(const ShaderPaths& paths);
    void deleteProgram();

protected:
    void onAfterDeserialize() override;

public:
    Shader(
        const VirtualPath& path, const ShaderPaths& sources,
        ShaderLayout&& layout_
    );

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    ~Shader() override;

    [[nodiscard]] std::string getTypeName() const override { return "Shader"; };

    [[nodiscard]] const ShaderPaths& getSourcesPaths() const noexcept {
        return sourcesPaths;
    }
    [[nodiscard]] const CodeGeneration&
    getCodeGenerationParams() const noexcept { return codeGenerationParams; }
    [[nodiscard]] uint32_t getGlId() const noexcept { return glId; }
    [[nodiscard]] const ShaderLayout& getShaderLayout() const noexcept {
        return layout;
    }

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

    GENERATE_SERIALIZATION(
        SERIALIZE_FIELD(sourcesPaths),
        SERIALIZE_FIELD_DEFAULT(codeGenerationParams, CodeGeneration())
    )
};

GENERATE_ENUM_SERIALIZATION(Shader::ShaderType,
    ENUM_OPTION(Shader::ShaderType::VERTEX, "vertex"),
    ENUM_OPTION(Shader::ShaderType::FRAGMENT, "fragment"),
    ENUM_OPTION(Shader::ShaderType::COMPUTE, "compute")
)


#endif // ENGINE_GRAPHICS_SHADER_H_
