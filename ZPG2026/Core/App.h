/**
 * @file App.h
 *
 * @author SKL0067
 **/
#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>

#include "../Utils/Constants.h"
#include "Window.h"
#include "Controller.h"
#include "Camera.h"
#include "../Scene/Scenes.h"

enum class ResizeMode {
	CORRECT,
	WRONG_PROJECTION,
	WRONG_VIEWPORT
};

class App
{
	public:
		App();
		~App();
		void run();

		void setCurrentScene(int index);
		void switchScene(int step);
		void resize(int width, int height);
		void cycleResizeMode();
		void cycleClickMode();
		void toggleFlashlight();
		void cycleFlashlightEdge();
		void sceneKey(int key);
		void requestClick(double x, double y);
		Camera& getCamera();
	private:
		static void errorCallback(int error, const char* description);
		void printVersionInfo() const;
		void buildScenes();
		void applyFramebufferSize();
		void updateTitle();
		void processClick();

		Window* window = nullptr;
		Camera camera;
		Controller controller;
		std::vector<Scene*> scenes;
		Scene* currentScene = nullptr;
		int currentSceneIndex = 0;
		ResizeMode resizeMode = ResizeMode::CORRECT;
		int framebufferWidth = 0;
		int framebufferHeight = 0;
		ClickMode clickMode = ClickMode::SELECT;
		bool clickPending = false;
		double clickX = 0.0;
		double clickY = 0.0;
};
