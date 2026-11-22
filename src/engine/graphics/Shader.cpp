#include "Shader.hpp"

#include <vector>

#include "ShaderMeta.hpp"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "engine/utils/exc/ShaderExceptions.hpp"
#include "engine/utils/exc/GeneralExceptions.hpp"
#include "engine/graphics/ShaderLayout.hpp"

uint32_t Shader::compileStage(const GLenum stage, const std::string& source) const {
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

Shader::Shader(
    const ShaderMeta::ShaderSources& sources, ShaderLayout&& layout_
) : layout(std::make_unique<ShaderLayout>(std::move(layout_))) {
    glId = glCreateProgram();
    std::vector<uint32_t> attachedShaders;

    try {
        std::string vertexSource;
        std::string fragmentSource;
        std::string computeSource;

        if (sources.contains(ShaderMeta::ShaderType::VERTEX))
            vertexSource = sources.at(ShaderMeta::ShaderType::VERTEX);
        if (sources.contains(ShaderMeta::ShaderType::FRAGMENT))
            fragmentSource = sources.at(ShaderMeta::ShaderType::FRAGMENT);
        if (sources.contains(ShaderMeta::ShaderType::COMPUTE))
            computeSource = sources.at(ShaderMeta::ShaderType::COMPUTE);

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
            glGetProgramInfoLog(glId, ERROR_BUFFER_SIZE, nullptr, infoLog);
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

Shader::Shader(Shader&& other) noexcept 
    : glId(other.glId),
    uniformLocations(std::move(other.uniformLocations)),
    layout(std::move(other.layout))
{
    other.glId = NO_SHADER;
}

Shader& Shader::operator=(Shader&& other) noexcept 
{
    if (this != &other) {
        if (glId != NO_SHADER) {
            glDeleteProgram(glId); 
        }
        glId = other.glId;
        layout = std::move(other.layout);
        uniformLocations = std::move(other.uniformLocations);
        other.glId = NO_SHADER;
    }
    return *this;
}

Shader::~Shader() {
    if (glId == NO_SHADER) return;
    glDeleteProgram(glId);
}

void Shader::use() const {
    glUseProgram(glId);
}

GLint Shader::getUniformLocation(const std::string& name) {
    const auto found = uniformLocations.find(name);
    if (found == uniformLocations.end()) {
        GLint location = glGetUniformLocation(glId, name.c_str());
        uniformLocations.try_emplace(name, location);
        return location;
    }
    return found->second;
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
