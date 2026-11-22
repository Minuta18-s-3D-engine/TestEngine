#include "Shader.hpp"

#include <vector>

#include "ShaderMeta.hpp"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "engine/utils/exc/ShaderExceptions.hpp"
#include "engine/utils/exc/GeneralExceptions.hpp"
#include "engine/graphics/ShaderLayout.hpp"
#include "engine/project/File.hpp"
#include "engine/materials/templateGenerators/ShaderCodeGenerator.hpp"

ShaderCodeGenerator Shader::generator{
    ShaderCodeGenerator::FormattingOptions()
};

GLint Shader::getUniformLocation(const std::string& name) {
    const auto found = uniformLocations.find(name);
    if (found == uniformLocations.end()) {
        GLint location = glGetUniformLocation(glId, name.c_str());
        uniformLocations.try_emplace(name, location);
        return location;
    }
    return found->second;
}

uint32_t Shader::compileStage(
    const GLenum stage, const std::string& source
) const {
    const char* code = source.c_str();
    uint32_t shaderId = glCreateShader(stage);
    glShaderSource(shaderId, 1, &code, nullptr);
    glCompileShader(shaderId);

    GLint success;
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[ERROR_BUFFER_SIZE];
        glGetShaderInfoLog(
            shaderId,
            static_cast<GLsizei>(ERROR_BUFFER_SIZE),
            nullptr,
            infoLog
        );
        glDeleteShader(shaderId);
        throw exc::shader_exceptions::compilation_failed(
            "Shader compilation failed: " + std::string(infoLog)
        );
    }
    return shaderId;
}

bool Shader::shouldGenerateUnpack(ShaderType stageType) const {
    if (std::holds_alternative<std::string>(
        codeGenerationParams.generateUnpack
    )) {
        return stageType != ShaderType::COMPUTE;
    }

    return std::get<bool>(codeGenerationParams.generateUnpack);
}

std::string Shader::generateShaderSource(
    const VirtualPath& path, const ShaderType stageType
) const {
    File shaderFile(path);
    const std::string rawSource = shaderFile.readAll();

    const bool generateUnpack = shouldGenerateUnpack(stageType);
    std::string fullSource = generator.generateShader(
        layout, rawSource, stageType, generateUnpack);
    return fullSource;
}

void Shader::linkProgram(const ShaderPaths &paths) {
    glId = glCreateProgram();
    std::vector<uint32_t> attachedShaders;

    try {
        std::string vertexSource;
        std::string fragmentSource;
        std::string computeSource;

        if (paths.contains(ShaderType::VERTEX)) {
            const VirtualPath& path = paths.at(ShaderType::VERTEX);
            vertexSource = generateShaderSource(path, ShaderType::VERTEX);
        }

        if (paths.contains(ShaderType::FRAGMENT)) {
            const VirtualPath& path = paths.at(ShaderType::FRAGMENT);
            fragmentSource = generateShaderSource(path, ShaderType::FRAGMENT);
        }

        if (paths.contains(ShaderType::COMPUTE)) {
            const VirtualPath& path = paths.at(ShaderType::COMPUTE);
            computeSource = generateShaderSource(path, ShaderType::COMPUTE);
        }

        if (!vertexSource.empty() && !fragmentSource.empty()) {
            const uint32_t vertexId = compileStage(GL_VERTEX_SHADER, vertexSource);
            const uint32_t fragmentId = compileStage(GL_FRAGMENT_SHADER, fragmentSource);
            glAttachShader(glId, vertexId);
            glAttachShader(glId, fragmentId);
            attachedShaders.push_back(vertexId);
            attachedShaders.push_back(fragmentId);
        } else if (!computeSource.empty()) {
            const uint32_t computeId = compileStage(GL_COMPUTE_SHADER, computeSource);
            glAttachShader(glId, computeId);
            attachedShaders.push_back(computeId);
        } else {
            throw exc::invalid_argument("Invalid shader configuration");
        }

        glLinkProgram(glId);

        GLint success;
        glGetProgramiv(glId, GL_LINK_STATUS, &success);
        if (!success) {
            char infoLog[ERROR_BUFFER_SIZE];
            glGetProgramInfoLog(
                glId, static_cast<GLsizei>(ERROR_BUFFER_SIZE),
                nullptr, infoLog
            );
            throw exc::shader_exceptions::linking_failed(
                "Shader linking failed: " + std::string(infoLog)
            );
        }
    } catch (...) {
        if (glId != NO_SHADER) glDeleteProgram(glId);
        throw;
    }

    for (const uint32_t shaderStageId : attachedShaders) {
        glDeleteShader(shaderStageId);
    }
}

void Shader::deleteProgram() {
    if (glId == NO_SHADER) return;

    glDeleteProgram(glId);
    glId = NO_SHADER;
}

void Shader::onAfterDeserialize() {
    deleteProgram();
    uniformLocations.clear();

    linkProgram(sourcesPaths);
}

Shader::Shader(const VirtualPath &path) : Resource(path) {}

Shader::Shader(
    const VirtualPath& path, const ShaderPaths& sources,
    ShaderLayout&& layout_
) : Resource(path), layout(std::move(layout_)) {
    if (!layout.isFinalized()) {
        layout.finalize();
    }
    linkProgram(sources);
}

Shader::Shader(Shader&& other) noexcept
  : Resource(other),
    sourcesPaths(std::move(other.sourcesPaths)),
    codeGenerationParams(std::move(other.codeGenerationParams)),
    glId(other.glId),
    layout(std::move(other.layout)),
    uniformLocations(std::move(other.uniformLocations))
{
    other.glId = NO_SHADER;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        deleteProgram();
        uniformLocations.clear();

        Resource::operator=(other);
        sourcesPaths = std::move(other.sourcesPaths);
        codeGenerationParams = std::move(other.codeGenerationParams);
        layout = std::move(other.layout);
        glId = other.glId;
        uniformLocations = std::move(other.uniformLocations);

        other.glId = NO_SHADER;
    }
    return *this;
}

Shader::~Shader() {
    deleteProgram();
}

void Shader::use() const {
    glUseProgram(glId);
}

void Shader::setUniform1i(const std::string& name, int32_t value) {
    glUniform1i(getUniformLocation(name), value);
}

void Shader::setUniform1ui(const std::string& name, uint32_t value) {
    glUniform1ui(getUniformLocation(name), value);
}

void Shader::setUniform1f(const std::string& name, float value) {
    glUniform1f(getUniformLocation(name), value);
}

void Shader::setUniform1b(const std::string& name, bool value) {
    glUniform1i(getUniformLocation(name), value);
}

void Shader::setUniform2f(const std::string& name, const glm::vec2& value) {
    glUniform2f(getUniformLocation(name), value.x, value.y);
}

void Shader::setUniform2i(const std::string& name, const glm::ivec2& value) {
    glUniform2i(getUniformLocation(name), value.x, value.y);
}

void Shader::setUniform2ui(const std::string& name, const glm::uvec2& value) {
    glUniform2ui(getUniformLocation(name), value.x, value.y);
}

void Shader::setUniform3f(const std::string& name, const glm::vec3& value) {
    glUniform3f(getUniformLocation(name), value.x, value.y, value.z);
}

void Shader::setUniform3i(const std::string& name, const glm::ivec3& value) {
    glUniform3i(getUniformLocation(name), value.x, value.y, value.z);
}

void Shader::setUniform3ui(const std::string& name, const glm::uvec3& value) {
    glUniform3ui(getUniformLocation(name), value.x, value.y, value.z);
}

void Shader::setUniform4f(const std::string& name, const glm::vec4& value) {
    glUniform4f(getUniformLocation(name), value.x, value.y, value.z, value.w);
}

void Shader::setUniform4i(const std::string& name, const glm::ivec4& value) {
    glUniform4i(getUniformLocation(name), value.x, value.y, value.z, value.w);
}

void Shader::setUniform4ui(const std::string& name, const glm::uvec4& value) {
    glUniform4ui(getUniformLocation(name), value.x, value.y, value.z, value.w);
}

void Shader::setUniform2fv(const std::string& name, const glm::mat2& value) {
    glUniformMatrix2fv(
        getUniformLocation(name), 1, GL_FALSE, 
        glm::value_ptr(value)
    );
}

void Shader::setUniform3fv(const std::string& name, const glm::mat3& value) {
    glUniformMatrix3fv(
        getUniformLocation(name), 1, GL_FALSE, 
        glm::value_ptr(value)
    );
}

void Shader::setUniform4fv(const std::string& name, const glm::mat4& value) {
    glUniformMatrix4fv(
        getUniformLocation(name), 1, GL_FALSE, 
        glm::value_ptr(value)
    );
}
