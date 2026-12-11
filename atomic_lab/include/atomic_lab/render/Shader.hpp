#pragma once

#include <glm/glm.hpp>
#include <string>

namespace atomic_lab::render {

class Shader {
public:
    Shader() = default;
    ~Shader();

    bool compileFromSource(const std::string& vertexSrc, const std::string& fragmentSrc);
    void use() const;

    void setMat4(const std::string& name, const glm::mat4& mat) const;
    void setVec3(const std::string& name, const glm::vec3& vec) const;
    void setVec4(const std::string& name, const glm::vec4& vec) const;
    void setFloat(const std::string& name, float value) const;

private:
    unsigned int programId_ = 0;
};

} // namespace atomic_lab::render
