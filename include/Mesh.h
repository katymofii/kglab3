#pragma once

#include <glad/glad.h>
#include <vector>
#include <string>
#include "Math3D.h"

struct Vertex {
    Vec3 position;
    Vec3 normal;
    float u, v;
};

class Mesh {
public:
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;
    GLsizei indexCount = 0;

    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;
    void drawLines() const;

    static Mesh* createRing(float innerR, float outerR, int segments = 64);
    static Mesh* createOrbitLine(float radius, int segments = 128);
    static Mesh* createSkyboxCube();
    static Mesh* loadOBJ(const std::string& path);
};
