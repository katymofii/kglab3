#pragma once

#include <glad/glad.h>
#include <string>

class Texture {
public:
    static GLuint loadBMP(const std::string& path);
    static GLuint loadCubemap(const std::string& folder);
};
