/**
 * @file LoginScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

class LoginScene : public Scene
{
public:
	LoginScene() : Scene("Login model (cv3)") {}

	void build() override
	{
		addSignature();
	}
};

REGISTER_SCENE(LoginScene, 3)
