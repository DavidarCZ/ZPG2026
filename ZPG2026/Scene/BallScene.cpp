/**
 * @file BallScene.cpp
 *
 * @author SKL0067
 **/
#include "Scene.h"

class BallScene : public Scene
{
public:
	BallScene() : Scene("Ball (cv2-3)") {}

	void build() override
	{
		add(Mesh::SPHERE, Shading::NORMALS);
		addSignature().translate({ 0.0f, -1.15f, 0.5f }).scale(0.2f);
	}
};

REGISTER_SCENE(BallScene, 2)
