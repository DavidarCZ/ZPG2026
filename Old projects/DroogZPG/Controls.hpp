#pragma once
#include <GLFW/glfw3.h>

class Camera;
class MultiShaderForestScene;
class ModelScene;

class Controls {
public:
    Controls(GLFWwindow* window, Camera* camera);
    
    void setupCallbacks();
    void processInput(float deltaTime);
    void processSceneSwitching(size_t& currentSceneIndex, size_t sceneCount);
    void processFlashlightToggle(MultiShaderForestScene* forestScene);
    void processSkyboxToggle(ModelScene* modelScene);
    bool shouldClose() const;
    
    Camera* getCamera() { return camera; }
    
private:
    GLFWwindow* window;
    Camera* camera;
    bool firstMouse;
    float lastX;
    float lastY;
    bool tabPressed;
    bool rightMousePressed;
    bool fPressed;
    bool tPressed;
    
    void processCameraInput(float deltaTime);
    
    static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
};