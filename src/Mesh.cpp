#include "Mesh.h"
#include <cmath>
#include <fstream>
#include <sstream>
#include <iostream>

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    indexCount = (GLsizei)indices.size();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(Vec3)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(2 * sizeof(Vec3)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Mesh::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Mesh::drawLines() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_LINE_LOOP, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

Mesh* Mesh::createRing(float innerR, float outerR, int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    const float PI = 3.1415926535f;

    for (int i = 0; i <= segments; ++i) {
        float angle = (float)i / segments * 2.0f * PI;
        float c = std::cos(angle);
        float s = std::sin(angle);

        Vertex vIn  = { Vec3(innerR * c, 0.0f, innerR * s), Vec3(0.0f, 1.0f, 0.0f), 0.0f, (float)i / segments };
        Vertex vOut = { Vec3(outerR * c, 0.0f, outerR * s), Vec3(0.0f, 1.0f, 0.0f), 1.0f, (float)i / segments };
        vertices.push_back(vIn);
        vertices.push_back(vOut);
    }

    for (int i = 0; i < segments; ++i) {
        unsigned int base = i * 2;
        indices.push_back(base);
        indices.push_back(base + 1);
        indices.push_back(base + 2);
        indices.push_back(base + 1);
        indices.push_back(base + 3);
        indices.push_back(base + 2);
    }

    return new Mesh(vertices, indices);
}

Mesh* Mesh::createOrbitLine(float radius, int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    const float PI = 3.1415926535f;

    for (int i = 0; i < segments; ++i) {
        float a = (float)i / segments * 2.0f * PI;
        vertices.push_back({ Vec3(radius * std::cos(a), 0.0f, radius * std::sin(a)), Vec3(0, 1, 0), 0.0f, 0.0f });
        indices.push_back((unsigned int)i);
    }
    return new Mesh(vertices, indices);
}

Mesh* Mesh::createSkyboxCube() {
    std::vector<Vertex> vertices = {
        { Vec3(-1, -1, -1), Vec3(0,0,0), 0, 0 },
        { Vec3( 1, -1, -1), Vec3(0,0,0), 0, 0 },
        { Vec3( 1,  1, -1), Vec3(0,0,0), 0, 0 },
        { Vec3(-1,  1, -1), Vec3(0,0,0), 0, 0 },
        { Vec3(-1, -1,  1), Vec3(0,0,0), 0, 0 },
        { Vec3( 1, -1,  1), Vec3(0,0,0), 0, 0 },
        { Vec3( 1,  1,  1), Vec3(0,0,0), 0, 0 },
        { Vec3(-1,  1,  1), Vec3(0,0,0), 0, 0 }
    };
    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,
        4, 6, 5, 6, 4, 7,
        4, 0, 3, 3, 7, 4,
        1, 5, 6, 6, 2, 1,
        3, 2, 6, 6, 7, 3,
        4, 5, 1, 1, 0, 4
    };
    return new Mesh(vertices, indices);
}

Mesh* Mesh::loadOBJ(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open OBJ model: " << path << std::endl;
        return createSkyboxCube();
    }

    std::vector<Vec3> positions;
    std::vector<Vec3> normals;
    std::vector<std::pair<float, float>> uvs;
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string prefix;
        ss >> prefix;

        if (prefix == "v") {
            Vec3 p;
            ss >> p.x >> p.y >> p.z;
            positions.push_back(p);
        } else if (prefix == "vn") {
            Vec3 n;
            ss >> n.x >> n.y >> n.z;
            normals.push_back(n.normalized());
        } else if (prefix == "vt") {
            float u, v;
            ss >> u >> v;
            uvs.push_back({u, v});
        } else if (prefix == "f") {
            std::vector<unsigned int> faceIdx;
            std::string token;
            while (ss >> token) {
                int vi = 0, ti = 0, ni = 0;
                char slash;
                std::istringstream ts(token);
                ts >> vi;
                if (ts.peek() == '/') {
                    ts >> slash;
                    if (ts.peek() != '/') ts >> ti;
                    if (ts.peek() == '/') {
                        ts >> slash;
                        ts >> ni;
                    }
                }
                Vertex vert;
                vert.position = (vi > 0 && vi <= (int)positions.size()) ? positions[vi - 1] : Vec3();
                vert.normal   = (ni > 0 && ni <= (int)normals.size())   ? normals[ni - 1]   : Vec3(0, 1, 0);
                if (ti > 0 && ti <= (int)uvs.size()) {
                    vert.u = uvs[ti - 1].first;
                    vert.v = uvs[ti - 1].second;
                } else {
                    vert.u = vert.position.x * 0.4f + 0.5f;
                    vert.v = vert.position.y * 0.4f + 0.5f;
                }
                faceIdx.push_back((unsigned int)vertices.size());
                vertices.push_back(vert);
            }
            for (size_t k = 1; k + 1 < faceIdx.size(); ++k) {
                indices.push_back(faceIdx[0]);
                indices.push_back(faceIdx[k]);
                indices.push_back(faceIdx[k + 1]);
            }
        }
    }

    return new Mesh(vertices, indices);
}
