#include "atomic_lab/render/Shader.hpp"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

namespace atomic_lab::render {

Shader::~Shader() {
    if (programId_ != 0) {
        glDeleteProgram(programId_);
    }
}

bool Shader::compileFromSource(const std::string& vertexSrc, const std::string& fragmentSrc) {
    auto compileStage = [](unsigned int type, const std::string& src) -> unsigned int {
        unsigned int id = glCreateShader(type);
        const char* cstr = src.c_str();
        glShaderSource(id, 1, &cstr, nullptr);
        glCompileShader(id);

        int success = 0;
        glGetShaderiv(id, GL_COMPILE_STATUS, &success);
        if (!success) {
            char log[512];
            glGetShaderInfoLog(id, sizeof(log), nullptr, log);
            std::cerr << "Erro ao compilar shader: " << log << "\n";
            glDeleteShader(id);
            return 0;
        }
        return id;
    };

    unsigned int vs = compileStage(GL_VERTEX_SHADER, vertexSrc);
    unsigned int fs = compileStage(GL_FRAGMENT_SHADER, fragmentSrc);
    if (!vs || !fs) return false;

    programId_ = glCreateProgram();
    glAttachShader(programId_, vs);
    glAttachShader(programId_, fs);
    glLinkProgram(programId_);

    glDeleteShader(vs);
    glDeleteShader(fs);

    int success = 0;
    glGetProgramiv(programId_, GL_LINK_STATUS, &success);
    if (!success) {
        char log[512];
        glGetProgramInfoLog(programId_, sizeof(log), nullptr, log);
        std::cerr << "Erro ao linkar shader: " << log << "\n";
        glDeleteProgram(programId_);
        programId_ = 0;
        return false;
    }
    return true;
}

void Shader::use() const {
    glUseProgram(programId_);
}

void Shader::setMat4(const std::string& name, const glm::mat4& mat) const {
    glUniformMatrix4fv(glGetUniformLocation(programId_, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) const {
    glUniform3fv(glGetUniformLocation(programId_, name.c_str()), 1, glm::value_ptr(vec));
}

void Shader::setVec4(const std::string& name, const glm::vec4& vec) const {
    glUniform4fv(glGetUniformLocation(programId_, name.c_str()), 1, glm::value_ptr(vec));
}

void Shader::setFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(programId_, name.c_str()), value);
}

} // namespace atomic_lab::render
