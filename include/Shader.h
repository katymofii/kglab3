#pragma once

#include <glad/glad.h>
#include <string>
#include "Math3D.h"

class Shader {
public:
    GLuint id;

    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    void use() const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec3(const std::string& name, const Vec3& v) const;
    void setMat4(const std::string& name, const Mat4& mat) const;

private:
    std::string readFile(const std::string& path) const;
    GLuint compileShader(GLenum type, const std::string& source) const;
};
