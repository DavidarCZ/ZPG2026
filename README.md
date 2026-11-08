# ZPG2026

OpenGL project for ZPG (GLFW + GLAD + GLM). Open `ZPG2026.slnx` in Visual Studio and run (working directory is the `ZPG2026` project folder, shaders are loaded by relative paths).

**Controls:** `1`–`9` or `←`/`→` switch scenes · `W` `A` `S` `D` + `Space`/`Shift` move · hold right mouse button to look around · mouse wheel zoom · `R` cycle resize mode (correct / wrong projection / wrong viewport) · `Esc` quit

## Adding a scene

Create one `.cpp` file in `ZPG2026/Scene/` (and add it to the project). No header and no changes to `App` are needed, the scene registers itself:

```cpp
#include "Scene.h"

class MyScene : public Scene
{
public:
	MyScene() : Scene("My scene") {}

	void build() override
	{
		setCameraStart({ 0.0f, 1.0f, 5.0f }, { 0.0f, 0.0f, 0.0f });
		addPointLight({ 0.0f, 3.0f, 2.0f });

		add(Mesh::SPHERE, Shading::PHONG).translate({ -1.0f, 0.0f, 0.0f }).scale(0.5f).color({ 1.0f, 0.2f, 0.2f });
		add(Mesh::SUZI_SMOOTH, Shading::BLINN).translate({ 1.0f, 0.0f, 0.0f }).spin(45.0f).shininess(64.0f);
		addSignature().translate({ 0.0f, -1.0f, 0.0f }).scale(0.3f);
	}

	// optional - called every frame
	void animate(float time, float deltaTime) override {}
};

REGISTER_SCENE(MyScene, 10)   // 10 = position in the scene list (1-9 have keys, the rest via arrows)
```

### Building blocks (`Scene`)

| Call | What it does |
|---|---|
| `add(Mesh, Shading)` | new object, returns it for chaining |
| `addPivot()` | invisible object carrying only a transformation, others can `attachTo()` it |
| `addClock()`, `addSignature(lit)` | clock showing the current time, login model |
| `addSkybox(folder)` | cubemap sky from `posx/negx/posy/negy/posz/negz.jpg` in the folder |
| `addPointLight(position, color, intensity, Attenuation{kc, kl, kq})` | light owned by the scene, returns it (keep the pointer to move it in `animate`) |
| `addLightMarker(light, size)` | small glowing sphere that follows a light |
| `setCameraStart(position, target)` | camera placement when the scene is activated (target optional, default looks along -Z) |
| `random(min, max)` | random number, the same sequence on every run |

### Object calls (`DrawableObject`)

Transformations compose in the order of the calls, the first is the outermost: `translate(p).rotate(a).scale(s)` gives `M = T * R * S`.

- `translate(v)`, `rotate(degrees, axis = Y)`, `scale(v | f)`, `spin(degreesPerSecond, axis = Y)`, `transform(Transform*)`, `attachTo(parent)`
- `material(Material)`, `color(rgb)`, `shininess(h)`, `vertexColors()`, `treeColors(leaves)`
- `texture(file, repeat = 1)` – image texture, only for meshes with uv coordinates; `repeat` tiles it
- `uniform(name, value)` – constant uniform of the object's shader (e.g. `uniform("clipBackSpecular", 0)`)

**Meshes:** `TRIANGLE`, `RECTANGLE`, `PLAIN`, `SPHERE`, `SUZI_FLAT`, `SUZI_SMOOTH`, `TREE`, `BUSHES`, `GIFT`, `LOGIN`, `CLOCK`, `SUN`, `EARTH`, `MOON`, `ROCKET`, with uv: `PLAIN_TEXTURED`, `SHREK`, `FIONA`, `TOILET`, `SKYBOX` – new models go to `Model/ModelFactory` (a header array, or an OBJ/FBX file through `ModelFactory::load`, which uses Assimp).

**Shading:** `NORMALS`, `CONSTANT`, `AMBIENT`, `LAMBERT`, `PHONG`, `BLINN`, `PHONG_WRONG_NORMALS`, `CLOCK`, `UV` (uv coordinates as color), `SKYBOX` – new shader pairs go to `Shader/ShaderFactory`.
