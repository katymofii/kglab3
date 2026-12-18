#include "SolarSystem.h"
#include "Texture.h"
#include <cmath>

static Vec3 extractPos(const Mat4& m) {
    return Vec3(m.m[12], m.m[13], m.m[14]);
}

SolarSystem::SolarSystem() {
    auto loadM = [&](const std::string& p) {
        Mesh* m = Mesh::loadOBJ(p);
        ownedMeshes.push_back(m);
        return m;
    };

    Mesh* dollarMesh    = loadM("models/dollar.obj");
    Mesh* iconTileMesh  = loadM("models/icon_tile.obj");
    Mesh* googleMesh    = loadM("models/google.obj");
    Mesh* geminiMesh    = loadM("models/gemini.obj");
    Mesh* anthropicMesh = loadM("models/anthropic.obj");
    Mesh* claudeMesh    = loadM("models/claude.obj");
    Mesh* jensenMesh    = loadM("models/jensen_bust.obj");
    Mesh* auraMesh      = loadM("models/aura.obj");
    Mesh* nvidiaGpuMesh = loadM("models/nvidia_gpu.obj");
    Mesh* qwenMesh      = loadM("models/qwen.obj");
    Mesh* crystalMesh   = loadM("models/crystal.obj");
    Mesh* whaleMesh     = loadM("models/deepseek_whale.obj");

    Mesh* gpuRingMesh = Mesh::createRing(1.85f, 2.50f, 64);
    ownedMeshes.push_back(gpuRingMesh);
    unitOrbitLine = Mesh::createOrbitLine(1.0f, 128);

    auto loadT = [&](const std::string& p) {
        GLuint t = Texture::loadBMP(p);
        textures.push_back(t);
        return t;
    };

    GLuint texGold        = loadT("textures/gold.bmp");
    GLuint texOpenAI      = loadT("textures/openai_avatar.bmp");
    GLuint texChatGPT     = loadT("textures/chatgpt_avatar.bmp");
    GLuint texCodex       = loadT("textures/codex_avatar.bmp");
    GLuint texGoogle      = loadT("textures/google_4col.bmp");
    GLuint texGemini      = loadT("textures/gemini_mat.bmp");
    GLuint texAntigravity = loadT("textures/antigravity_avatar.bmp");
    GLuint texAnthropic   = loadT("textures/anthropic_mat.bmp");
    GLuint texClaude      = loadT("textures/claude_mat.bmp");
    GLuint texJensen      = loadT("textures/jensen_bust.bmp");
    GLuint texAura        = loadT("textures/aura_mat.bmp");
    GLuint texNvidia      = loadT("textures/nvidia_mat.bmp");
    GLuint texGpuRing     = loadT("textures/gpu_ring.bmp");
    GLuint texQwen        = loadT("textures/qwen_mat.bmp");
    GLuint texDeepSeek    = loadT("textures/deepseek_mat.bmp");

    bodies.push_back({ "Dollar_Sun",   dollarMesh,    texGold,        Mat4::identity(), Vec3(), true,  false });
    bodies.push_back({ "OpenAI",       iconTileMesh,  texOpenAI,      Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Google",       googleMesh,    texGoogle,      Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Anthropic",    anthropicMesh, texAnthropic,   Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Jensen_Huang", jensenMesh,    texJensen,      Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Qwen",         qwenMesh,      texQwen,        Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "DeepSeek",     whaleMesh,     texDeepSeek,    Mat4::identity(), Vec3(), true,  false });
    bodies.push_back({ "AURA",         auraMesh,      texAura,        Mat4::identity(), Vec3(), true,  true  });
    bodies.push_back({ "Gemini_Star",  geminiMesh,    texGemini,      Mat4::identity(), Vec3(), false, true  });

    bodies.push_back({ "ChatGPT",      iconTileMesh,  texChatGPT,     Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Codex",        iconTileMesh,  texCodex,       Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Antigravity",  iconTileMesh,  texAntigravity, Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Claude",       claudeMesh,    texClaude,      Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Jensen_Ring",  gpuRingMesh,   texGpuRing,     Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "NVIDIA_RTX",   nvidiaGpuMesh, texNvidia,      Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Qwen_Mini_1",  crystalMesh,   texQwen,        Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Qwen_Mini_2",  crystalMesh,   texQwen,        Mat4::identity(), Vec3(), false, true  });
    bodies.push_back({ "Qwen_Mini_3",  crystalMesh,   texQwen,        Mat4::identity(), Vec3(), false, true  });
}

SolarSystem::~SolarSystem() {
    for (Mesh* m : ownedMeshes) delete m;
    delete unitOrbitLine;
    glDeleteTextures((GLsizei)textures.size(), textures.data());
}

void SolarSystem::update(float t) {
    orbitTracks.clear();

    orbitTracks.push_back({ Mat4::identity(),  7.5f, Vec3(0.30f, 0.72f, 0.62f) });
    orbitTracks.push_back({ Mat4::identity(), 12.8f, Vec3(0.35f, 0.58f, 0.95f) });
    orbitTracks.push_back({ Mat4::translate(Vec3(0, 0.4f, 0)), 17.5f, Vec3(0.82f, 0.50f, 0.36f) });
    orbitTracks.push_back({ Mat4::identity(), 23.5f, Vec3(0.46f, 0.78f, 0.12f) });
    orbitTracks.push_back({ Mat4::translate(Vec3(0, -0.6f, 0)), 29.5f, Vec3(0.65f, 0.40f, 0.92f) });
    orbitTracks.push_back({ Mat4::rotate(0.22f, Vec3(0, 0, 1)), 32.5f, Vec3(0.28f, 0.68f, 0.98f) });

    bodies[0].modelMatrix = Mat4::rotate(t * 0.65f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(2.35f, 2.35f, 2.35f));
    bodies[0].worldPos = Vec3(0, 0, 0);
    dollarPos = bodies[0].worldPos;

    Mat4 openaiOrbit = Mat4::rotate(t * 0.72f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(7.5f, 0.0f, 0.0f));
    bodies[1].modelMatrix = openaiOrbit * Mat4::rotate(t * 0.85f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(1.25f, 1.25f, 1.25f));
    bodies[1].worldPos = extractPos(openaiOrbit);
    orbitTracks.push_back({ Mat4::translate(bodies[1].worldPos), 2.7f, Vec3(0.20f, 0.65f, 0.55f) });

    Mat4 chatOrbit = openaiOrbit * Mat4::rotate(t * 2.0f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(2.7f, 0.25f, 0.0f));
    bodies[9].modelMatrix = chatOrbit * Mat4::rotate(t * 1.4f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(0.72f, 0.72f, 0.72f));

    Mat4 codexOrbit = openaiOrbit * Mat4::rotate(t * 2.0f + 3.14f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(2.7f, -0.25f, 0.0f));
    bodies[10].modelMatrix = codexOrbit * Mat4::rotate(-t * 1.3f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(0.72f, 0.72f, 0.72f));

    Mat4 googleOrbit = Mat4::rotate(t * 0.52f + 1.9f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(12.8f, 0.0f, 0.0f));
    bodies[2].modelMatrix = googleOrbit * Mat4::rotate(t * 0.8f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(1.45f, 1.45f, 1.45f));
    bodies[2].worldPos = extractPos(googleOrbit);
    orbitTracks.push_back({ Mat4::translate(bodies[2].worldPos), 3.1f, Vec3(0.35f, 0.58f, 0.95f) });

    Mat4 geminiOrbit = googleOrbit * Mat4::rotate(t * 1.75f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(3.1f, 0.35f, 0.0f));
    bodies[8].modelMatrix = geminiOrbit * Mat4::rotate(t * 2.2f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(0.74f, 0.74f, 0.74f));
    bodies[8].worldPos = extractPos(geminiOrbit);

    Mat4 antiOrbit = googleOrbit * Mat4::rotate(t * 1.75f + 3.14f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(3.1f, -0.3f, 0.0f));
    bodies[11].modelMatrix = antiOrbit * Mat4::rotate(-t * 1.4f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(0.76f, 0.76f, 0.76f));

    Mat4 anthroOrbit = Mat4::rotate(t * 0.42f + 4.1f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(17.5f, 0.4f, 0.0f));
    bodies[3].modelMatrix = anthroOrbit * Mat4::rotate(t * 0.65f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(1.35f, 1.35f, 1.35f));
    bodies[3].worldPos = extractPos(anthroOrbit);
    orbitTracks.push_back({ Mat4::translate(bodies[3].worldPos), 2.6f, Vec3(0.82f, 0.50f, 0.36f) });

    Mat4 claudeOrbit = anthroOrbit * Mat4::rotate(t * 1.7f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(2.6f, 0.25f, 0.0f));
    bodies[12].modelMatrix = claudeOrbit * Mat4::rotate(t * 1.9f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(0.65f, 0.65f, 0.65f));

    Mat4 jensenOrbit = Mat4::rotate(t * 0.30f + 0.55f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(23.5f, 0.0f, 0.0f));
    bodies[4].modelMatrix = jensenOrbit * Mat4::rotate(t * 0.55f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(1.75f, 1.75f, 1.75f));
    bodies[4].worldPos = extractPos(jensenOrbit);
    nvidiaPos = bodies[4].worldPos;

    bodies[13].modelMatrix = jensenOrbit * Mat4::rotate(0.28f, Vec3(1, 0, 0.2f)) * Mat4::scale(Vec3(1.85f, 1.85f, 1.85f));
    orbitTracks.push_back({ Mat4::translate(bodies[4].worldPos), 5.4f, Vec3(0.48f, 0.85f, 0.15f) });

    Mat4 auraOrbit = jensenOrbit * Mat4::rotate(t * 1.15f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(5.4f, 0.85f, 0.0f));
    bodies[7].modelMatrix = auraOrbit * Mat4::rotate(t * 0.9f + 2.7f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(0.88f, 0.88f, 0.88f));
    bodies[7].worldPos = extractPos(auraOrbit);

    Mat4 gpuOrbit = jensenOrbit * Mat4::rotate(t * 1.15f + 3.14f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(5.4f, -0.5f, 0.0f));
    bodies[14].modelMatrix = gpuOrbit * Mat4::rotate(0.30f, Vec3(1, 0, 0.1f)) * Mat4::rotate(t * 1.4f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(0.88f, 0.88f, 0.88f));

    Mat4 qwenOrbit = Mat4::rotate(t * 0.24f + 3.3f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(29.5f, -0.6f, 0.0f));
    bodies[5].modelMatrix = qwenOrbit * Mat4::rotate(t * 0.9f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(1.45f, 1.45f, 1.45f));
    bodies[5].worldPos = extractPos(qwenOrbit);
    orbitTracks.push_back({ Mat4::translate(bodies[5].worldPos), 2.8f, Vec3(0.65f, 0.40f, 0.92f) });

    for (int k = 0; k < 3; ++k) {
        float phase = k * 2.094f;
        Mat4 mini = qwenOrbit * Mat4::rotate(t * 2.1f + phase, Vec3(0, 1, 0)) * Mat4::translate(Vec3(2.8f, 0.35f * (k - 1), 0.0f));
        bodies[15 + k].modelMatrix = mini * Mat4::rotate(t * 2.5f, Vec3(0.3f, 1, 0.2f)) * Mat4::scale(Vec3(0.48f, 0.48f, 0.48f));
    }

    Mat4 deepOrbit = Mat4::rotate(0.22f, Vec3(0, 0, 1)) * Mat4::rotate(-t * 0.46f, Vec3(0, 1, 0)) * Mat4::translate(Vec3(32.5f, 0.0f, 0.0f));
    bodies[6].modelMatrix = deepOrbit * Mat4::rotate(t * 0.9f, Vec3(0, 1, 0)) * Mat4::scale(Vec3(1.85f, 1.85f, 1.85f));
    bodies[6].worldPos = extractPos(deepOrbit);
    deepSeekPos = bodies[6].worldPos;
}

void SolarSystem::render(const Shader& shader, bool isShadowPass, int selectedIdx) const {
    for (int i = 0; i < (int)bodies.size(); ++i) {
        const auto& b = bodies[i];
        if (isShadowPass && !b.castShadow) continue;

        if (!isShadowPass && i == selectedIdx) {
            glStencilFunc(GL_ALWAYS, 1, 0xFF);
            glStencilMask(0xFF);
        } else if (!isShadowPass) {
            glStencilMask(0x00);
        }

        shader.setMat4("uModel", b.modelMatrix);
        if (!isShadowPass) {
            shader.setInt("uIsEmissive", b.isEmissive ? 1 : 0);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, b.texture);
            shader.setInt("uDiffuseTex", 0);
        }
        b.mesh->draw();
    }
}

void SolarSystem::renderOrbits(const Shader& orbitShader) const {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glStencilMask(0x00);
    for (const auto& track : orbitTracks) {
        Mat4 model = track.transform * Mat4::scale(Vec3(track.radius, 1.0f, track.radius));
        orbitShader.setMat4("uModel", model);
        orbitShader.setVec3("uColor", track.color);
        unitOrbitLine->drawLines();
    }
    glDisable(GL_BLEND);
}

void SolarSystem::renderSingleOutline(int idx, const Shader& outlineShader) const {
    if (idx < 0 || idx >= (int)bodies.size()) return;
    const auto& b = bodies[idx];
    Mat4 scaled = b.modelMatrix * Mat4::scale(Vec3(1.09f, 1.09f, 1.09f));
    outlineShader.setMat4("uModel", scaled);
    b.mesh->draw();
}
