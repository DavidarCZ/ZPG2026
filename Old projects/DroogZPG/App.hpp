#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <vector>
#include <memory>

#include "Shader.hpp"
#include "Model.hpp"
#include "trans/Transform.hpp"
#include "Camera.hpp"
#include "Controls.hpp"

#include "scenes/BaseScene.hpp"
#include "scenes/RotatingTriangleScene.hpp"
#include "scenes/RandomObjectsScene.hpp"
#include "scenes/SymmetricalBallsScene.hpp"
#include "scenes/ForestScene.hpp"
#include "scenes/MultiShaderForestScene.hpp"
#include "scenes/SolarSystemScene.hpp"
#include "scenes/CorrectOneBallScene.hpp"
#include "scenes/WrongOneBallScene.hpp"
#include "scenes/ModelScene.hpp"

class App {
public:
    App();
    ~App();

    void initialization();
    void run();

private:
    GLFWwindow* window;
    std::vector<std::unique_ptr<BaseScene>> scenes;
    size_t currentSceneIndex;
    
    std::unique_ptr<Camera> camera;
    std::unique_ptr<Controls> controls;
    
    float deltaTime;
    float lastFrame;
};