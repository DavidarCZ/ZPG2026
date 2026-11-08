/**
 * @file SceneRegistry.h
 *
 * @author SKL0067
 **/
#pragma once

#include <functional>
#include <memory>
#include <vector>

class Scene;

class SceneRegistry
{
public:
	using Factory = std::function<Scene*()>;

	static bool add(int order, Factory factory);
	static std::vector<std::unique_ptr<Scene>> createAll();
};

#define REGISTER_SCENE(SceneClass, order) \
	namespace { const bool SceneClass##Registered = SceneRegistry::add(order, []() -> Scene* { return new SceneClass(); }); }
