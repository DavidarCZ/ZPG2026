/**
 * @file SceneRegistry.cpp
 *
 * @author SKL0067
 **/
#include "SceneRegistry.h"

#include "Scene.h"
#include <algorithm>

namespace {
	struct Entry
	{
		int order;
		SceneRegistry::Factory factory;
	};

	std::vector<Entry>& entries()
	{
		static std::vector<Entry> registered;
		return registered;
	}
}

bool SceneRegistry::add(int order, Factory factory)
{
	entries().push_back({ order, std::move(factory) });
	return true;
}

std::vector<std::unique_ptr<Scene>> SceneRegistry::createAll()
{
	std::vector<Entry> sorted = entries();
	std::stable_sort(sorted.begin(), sorted.end(), [](const Entry& a, const Entry& b) { return a.order < b.order; });

	std::vector<std::unique_ptr<Scene>> scenes;
	for (const Entry& entry : sorted) {
		scenes.emplace_back(entry.factory());
	}
	return scenes;
}
