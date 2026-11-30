# ZPG2026

OpenGL project for ZPG (GLFW + GLAD + GLM). Open `ZPG2026.slnx` in Visual Studio and run (working directory is the `ZPG2026` project folder, shaders are loaded by relative paths).

**Controls:** `1`–`9`, `0` (scene 10) or `←`/`→` switch scenes · `W` `A` `S` `D` + `Space`/`Shift` move · hold right mouse button to look around · mouse wheel zoom · left click on the scene · `M` cycle click mode (select / place / path) · `F` flashlight (night forest, key `9`) · `G` flashlight edge (sharp / linear / smooth) · `R` cycle resize mode (correct / wrong projection / wrong viewport) · `Esc` quit

## Picking and unProject (cv9)

Every object gets a unique id 1–255 when it is added to a scene (`Scene::add`, the smallest unused number, 0 = background). `Scene::draw` writes the id into the stencil buffer (`glStencilFunc(GL_ALWAYS, id, 0xFF)` with `glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE)`). A left click is remembered by the `Controller` and processed in `App::processClick` after the scene is drawn and before the buffers are swapped: `glReadPixels` reads the color, depth and stencil value under the cursor, `glm::unProject` turns the pixel and its depth back into world coordinates, and the scene gets `onClick(mode, objectId, worldPosition)`.

The forest (key `4`) reacts to all three modes:

- **select** – clicking a red gift collects it, clicking a moving monkey removes it, other objects only print their id
- **place** – clicking the ground plants a tree at the clicked point
- **path** – two clicks on the ground mark two points, a monkey then moves between them, `p(t) = A + t (B − A)`, `t ∈ ⟨0, 1⟩` (`TransformLineMovement`)

Other scenes only print the id of the selected object.

## Adding a scene

1. `ZPG2026/Scene/MyScene.h`:

```cpp
#pragma once

#include "Scene.h"

class MyScene : public Scene
{
public:
	MyScene();
	void build() override;
};
```

2. `ZPG2026/Scene/MyScene.cpp`:

```cpp
#include "MyScene.h"

MyScene::MyScene() : Scene("My scene")
{
}

void MyScene::build()
{
	setCameraStart({ 0.0f, 1.0f, 5.0f }, { 0.0f, 0.0f, 0.0f });
	addPointLight({ 0.0f, 3.0f, 2.0f });

	add(Mesh::SPHERE, Shading::PHONG).translate({ -1.0f, 0.0f, 0.0f }).scale(0.5f).color({ 1.0f, 0.2f, 0.2f });
	add(Mesh::SUZI_SMOOTH, Shading::BLINN).translate({ 1.0f, 0.0f, 0.0f }).spin(45.0f).shininess(64.0f);
	addSignature().translate({ 0.0f, -1.0f, 0.0f }).scale(0.3f);
}
```

3. Add `#include "MyScene.h"` to `Scene/Scenes.h` and `this->scenes.push_back(new MyScene());` to `App::buildScenes` (the order there is the order of the keys).

Something that moves every frame goes to `void animate(float time, float deltaTime) override;`, reactions to mouse clicks go to `void onClick(ClickMode mode, int objectId, const glm::vec3& worldPosition) override;`.

### Building blocks (`Scene`)

| Call | What it does |
|---|---|
| `add(Mesh, Shading)` | new object, returns it for chaining |
| `addPivot()` | invisible object carrying only a transformation, others can `attachTo()` it |
| `addClock()`, `addSignature(lit)` | clock showing the current time, login model |
| `addSkybox(folder)` | cubemap sky from `posx/negx/posy/negy/posz/negz.jpg` in the folder |
| `addPointLight(position, color, intensity, Attenuation{kc, kl, kq})` | light owned by the scene, returns it (keep the pointer to move it in `animate`) |
| `addDirectionalLight(direction, color, intensity)` | light from a direction (sun, moon), no position, no attenuation |
| `addSpotLight(position, direction, cutOffDegrees, outerCutOffDegrees, color, intensity, Attenuation)` | point light shining inside a cone, full inside the inner angle, fading to zero at the outer angle |
| `addFlashlight()`, `toggleFlashlight()` | spot light that follows the camera (updated in `Scene::update`, the observer of the camera), off at start |
| `cycleFlashlightEdge()` | switches the cone edge: `SHARP` (cut at `cutOff`), `LINEAR` (`clamp((dotLF - alpha) / (beta - alpha), 0, 1)`), `SMOOTH` (`smoothstep`) |
| `addLightMarker(light, size)` | small glowing sphere that follows a light |
| `setCameraStart(position, target)` | camera placement when the scene is activated (target optional, default looks along -Z) |
| `random(min, max)` | random number, the same sequence on every run |
| `find(id)`, `remove(object)` | object with the given picking id (or `nullptr`), delete an object from the scene |

### Object calls (`DrawableObject`)

Transformations compose in the order of the calls, the first is the outermost: `translate(p).rotate(a).scale(s)` gives `M = T * R * S`.

- `translate(v)`, `rotate(degrees, axis = Y)`, `scale(v | f)`, `spin(degreesPerSecond, axis = Y)`, `transform(Transform*)`, `attachTo(parent)`
- `material(Material)`, `color(rgb)`, `shininess(h)`, `vertexColors()`, `treeColors(leaves)`
- `texture(file, repeat = 1)` – image texture, only for meshes with uv coordinates; `repeat` tiles it
- `uniform(name, value)` – constant uniform of the object's shader (e.g. `uniform("clipBackSpecular", 0)`)

**Meshes:** `TRIANGLE`, `RECTANGLE`, `PLAIN`, `SPHERE`, `SUZI_FLAT`, `SUZI_SMOOTH`, `TREE`, `BUSHES`, `GIFT`, `LOGIN`, `CLOCK`, `SUN`, `EARTH`, `MOON`, `ROCKET`, with uv: `PLAIN_TEXTURED`, `SHREK`, `FIONA`, `TOILET`, `SKYBOX` – new models go to `Model/ModelFactory` (a header array, or an OBJ/FBX file through `ModelFactory::load`, which uses Assimp).

**Shading:** `NORMALS`, `RED`, `GREEN`, `BLUE` (one fixed color, cv2), `CONSTANT`, `AMBIENT`, `LAMBERT`, `PHONG`, `BLINN`, `PHONG_WRONG_NORMALS`, `CLOCK`, `UV` (uv coordinates as color), `SKYBOX` – new shader pairs go to `Shader/ShaderFactory`.
