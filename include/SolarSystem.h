#pragma once

#include <vector>
#include <string>
#include "Math3D.h"
#include "Mesh.h"
#include "Shader.h"

struct CelestialBody {
    std::string name;
    Mesh* mesh = nullptr;
    GLuint texture = 0;
    Mat4 modelMatrix = Mat4::identity();
    Vec3 worldPos = Vec3(0, 0, 0);
    bool isEmissive = false;
    bool castShadow = true;
};

struct OrbitTrack {
    Mat4 transform = Mat4::identity();
    float radius = 1.0f;
    Vec3 color = Vec3(0.4f, 0.5f, 0.7f);
};

class SolarSystem {
public:
    std::vector<CelestialBody> bodies;

    Vec3 dollarPos   = Vec3(0.0f, 0.0f, 0.0f);
    Vec3 nvidiaPos   = Vec3(0.0f, 0.0f, 0.0f);
    Vec3 deepSeekPos = Vec3(0.0f, 0.0f, 0.0f);

    SolarSystem();
    ~SolarSystem();

    void update(float timeSec);
    void render(const Shader& shader, bool isShadowPass, int selectedIdx = -1) const;
    void renderOrbits(const Shader& orbitShader) const;
    void renderSingleOutline(int idx, const Shader& outlineShader) const;

private:
    Mesh* unitOrbitLine = nullptr;
    std::vector<Mesh*> ownedMeshes;
    std::vector<GLuint> textures;
    std::vector<OrbitTrack> orbitTracks;
};
