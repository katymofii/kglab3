#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "Math3D.h"
#include "Shader.h"
#include "Camera.h"
#include "Texture.h"
#include "Mesh.h"
#include "SolarSystem.h"

static const unsigned int SCR_WIDTH = 1280;
static const unsigned int SCR_HEIGHT = 800;
static const unsigned int SHADOW_SIZE = 1024;

Camera camera(Vec3(0.0f, 19.0f, 44.0f));
float lastX = SCR_WIDTH * 0.5f;
float lastY = SCR_HEIGHT * 0.5f;
bool firstMouse = true;
bool mouseCaptured = false;
bool isPaused = false;
int selectedBody = 4; // NVIDIA RTX selected by default for Stencil outline

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    if (!mouseCaptured) return;
    float x = (float)xpos;
    float y = (float)ypos;
    if (firstMouse) {
        lastX = x;
        lastY = y;
        firstMouse = false;
    }
    camera.processMouse(x - lastX, lastY - y);
    lastX = x;
    lastY = y;
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        mouseCaptured = !mouseCaptured;
        glfwSetInputMode(window, GLFW_CURSOR, mouseCaptured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        firstMouse = true;
    }
}

void scrollCallback(GLFWwindow* window, double xOffset, double yOffset) {
    camera.processScroll((float)yOffset);
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action != GLFW_PRESS) return;
    if (key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, true);
    if (key == GLFW_KEY_SPACE)  isPaused = !isPaused;
    if (key >= GLFW_KEY_0 && key <= GLFW_KEY_9) {
        selectedBody = (key == GLFW_KEY_0) ? -1 : (key - GLFW_KEY_1);
    }
}

void processInput(GLFWwindow* window, float dt) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.processKeyboard(CameraMove::Forward, dt);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.processKeyboard(CameraMove::Backward, dt);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.processKeyboard(CameraMove::Left, dt);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.processKeyboard(CameraMove::Right, dt);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera.processKeyboard(CameraMove::Up, dt);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera.processKeyboard(CameraMove::Down, dt);

    float lookStep = 180.0f * dt;
    if (glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_PRESS) camera.processMouse(-lookStep, 0.0f);
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) camera.processMouse(lookStep, 0.0f);
    if (glfwGetKey(window, GLFW_KEY_UP)    == GLFW_PRESS) camera.processMouse(0.0f, lookStep);
    if (glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_PRESS) camera.processMouse(0.0f, -lookStep);
}

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_STENCIL_BITS, 8);
    glfwWindowHint(GLFW_SAMPLES, 4);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Lab 3 - AI Giants 3D Solar System", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    Shader mainShader("shaders/main.vert", "shaders/main.frag");
    Shader skyboxShader("shaders/skybox.vert", "shaders/skybox.frag");
    Shader shadowShader("shaders/shadow.vert", "shaders/shadow.frag");
    Shader outlineShader("shaders/main.vert", "shaders/outline.frag");
    Shader orbitShader("shaders/main.vert", "shaders/orbit.frag");

    GLuint skyboxTex = Texture::loadCubemap("textures/skybox");
    Mesh* skyboxCube = Mesh::createSkyboxCube();
    SolarSystem solarSystem;

    // Shadow Map FBO
    GLuint shadowFBO = 0, shadowMap = 0;
    glGenFramebuffers(1, &shadowFBO);
    glGenTextures(1, &shadowMap);
    glBindTexture(GL_TEXTURE_2D, shadowMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_SIZE, SHADOW_SIZE, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    float simTime = 0.0f;
    float lastFrame = (float)glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        float dt = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, dt);
        if (!isPaused) simTime += dt;

        solarSystem.update(simTime);

        // 1. Shadow Pass (from DeepSeek outer blue light)
        Mat4 lightProj = Mat4::ortho(-38.0f, 38.0f, -38.0f, 38.0f, 1.0f, 100.0f);
        Mat4 lightView = Mat4::lookAt(solarSystem.deepSeekPos, Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
        Mat4 lightSpaceMatrix = lightProj * lightView;

        glViewport(0, 0, SHADOW_SIZE, SHADOW_SIZE);
        glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
        glClear(GL_DEPTH_BUFFER_BIT);
        shadowShader.use();
        shadowShader.setMat4("uLightSpaceMatrix", lightSpaceMatrix);
        solarSystem.render(shadowShader, true);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // 2. Main Pass (3D Logos + Lighting + Shadows + Orbit Lines)
        int fbWidth = 0, fbHeight = 0;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
        glViewport(0, 0, fbWidth, fbHeight);
        glClearColor(0.01f, 0.01f, 0.02f, 1.0f);
        glStencilMask(0xFF);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        float aspect = (float)fbWidth / (float)(fbHeight ? fbHeight : 1);
        Mat4 projection = Mat4::perspective(camera.fovDeg * 3.1415926535f / 180.0f, aspect, 0.1f, 260.0f);
        Mat4 view = camera.getViewMatrix();

        mainShader.use();
        mainShader.setMat4("uView", view);
        mainShader.setMat4("uProjection", projection);
        mainShader.setMat4("uLightSpaceMatrix", lightSpaceMatrix);
        mainShader.setVec3("uViewPos", camera.position);
        mainShader.setVec3("uDollarPos", solarSystem.dollarPos);
        mainShader.setVec3("uNvidiaPos", solarSystem.nvidiaPos);
        mainShader.setVec3("uDeepSeekPos", solarSystem.deepSeekPos);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, shadowMap);
        mainShader.setInt("uShadowMap", 1);

        solarSystem.render(mainShader, false, selectedBody);

        // Glowing orbital paths
        orbitShader.use();
        orbitShader.setMat4("uView", view);
        orbitShader.setMat4("uProjection", projection);
        orbitShader.setMat4("uLightSpaceMatrix", lightSpaceMatrix);
        solarSystem.renderOrbits(orbitShader);

        // 3. Real Milky Way Skybox Cubemap Pass
        glDepthFunc(GL_LEQUAL);
        glStencilMask(0x00);
        glStencilFunc(GL_ALWAYS, 1, 0xFF);
        skyboxShader.use();
        Mat4 viewNoTrans = view;
        viewNoTrans.m[12] = viewNoTrans.m[13] = viewNoTrans.m[14] = 0.0f;
        skyboxShader.setMat4("uViewNoTrans", viewNoTrans);
        skyboxShader.setMat4("uProjection", projection);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTex);
        skyboxShader.setInt("uSkybox", 0);
        skyboxCube->draw();
        glDepthFunc(GL_LESS);

        // 4. Stencil Outline Pass (keys 1..9)
        if (selectedBody >= 0) {
            glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
            glStencilMask(0x00);
            glDisable(GL_DEPTH_TEST);

            outlineShader.use();
            outlineShader.setMat4("uView", view);
            outlineShader.setMat4("uProjection", projection);
            outlineShader.setMat4("uLightSpaceMatrix", lightSpaceMatrix);
            solarSystem.renderSingleOutline(selectedBody, outlineShader);

            glStencilMask(0xFF);
            glStencilFunc(GL_ALWAYS, 1, 0xFF);
            glEnable(GL_DEPTH_TEST);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    delete skyboxCube;
    glDeleteTextures(1, &skyboxTex);
    glDeleteTextures(1, &shadowMap);
    glDeleteFramebuffers(1, &shadowFBO);
    glfwTerminate();
    return 0;
}
