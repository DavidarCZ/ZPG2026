# ZPG – vzorce z přednášek přiřazené k našemu kódu

Každá kapitola má tabulku: **vlevo** vzorec nebo kód z přednášky / cvičení, **vpravo** řádek našeho kódu, který dělá přesně tuhle část. Pod tabulkou jsou rozdíly a spočítané příklady.

Značení: `[x, y, z]` bod, `(x, y, z)` vektor, `^` jednotkový vektor, `·` skalární součin, `×` vektorový součin.

---

## 1. VBO a VAO
*Přednáška 2 (slajdy 27–33), cvičení 2 · náš soubor `Model/Model.cpp`*

| Přednáška / cvičení | Náš kód |
|---|---|
| VBO = paměť na GPU s daty vrcholů | `GLuint VBO = 0;` (člen třídy `Model`) |
| `glGenBuffers(1, &VBO);` | `glGenBuffers(1, &this->VBO);` |
| `glBindBuffer(GL_ARRAY_BUFFER, VBO);` | `glBindBuffer(GL_ARRAY_BUFFER, this->VBO);` |
| `glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);` | `glBufferData(GL_ARRAY_BUFFER, floatCount * sizeof(float), vertices, GL_STATIC_DRAW);` |
| VAO = jak číst data ve VBO | `GLuint VAO = 0;` |
| `glGenVertexArrays(1, &VAO);` `glBindVertexArray(VAO);` | `glGenVertexArrays(1, &this->VAO);` `glBindVertexArray(this->VAO);` |
| `glEnableVertexAttribArray(0);` | `glEnableVertexAttribArray(location);` (v `enableAttribute`) |
| `glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (GLvoid*)0);` | `glVertexAttribPointer(location, components, GL_FLOAT, GL_FALSE, strideInFloats * sizeof(float), (GLvoid*)(offsetInFloats * sizeof(float)));` |
| pozice: index 0, 3 složky, offset 0 | `this->enableAttribute(0, 3, floats, 0);` |
| barva / normála: index 1, offset `3 * sizeof(float)` | `this->enableAttribute(1, 3, floats, 3);` |
| stride = 6 floatů | `const int floats = this->floatsPerVertex(layout);` (6, 8 nebo 9) |
| `glBindVertexArray(VAO);` `glDrawArrays(GL_TRIANGLES, 0, 3);` | `glBindVertexArray(this->VAO);` `glDrawArrays(GL_TRIANGLES, 0, this->vertexCount);` |
| počet vrcholů (3 pro trojúhelník) | `this->vertexCount = static_cast<GLsizei>(floatCount / floats);` |
| Model = VBO + VAO | `class Model { GLuint VBO; GLuint VAO; GLsizei vertexCount; ... }` |

**Rozdíl:** cvičení má napevno 6 floatů (pozice + barva), my `VertexLayout`, protože modely mají 6, 8 nebo 9 floatů na vrchol.

**Příklady**
- Pozice + barva: stride `6 · 4 = 24 B`, barva offset `12 B`, 18 floatů → **3 vrcholy**.
- Pozice + normála + uv: stride `32 B`, normála `12 B`, uv `24 B`; čtverec = 6 vrcholů = **48 floatů**.

---

## 2. Kompilace shaderu a kontrola chyb
*Přednáška 2 (slajdy 17–20), cvičení 2, zadání 2 bod 2 · `Shader/Shader.cpp`, `Shader/ShaderProgram.cpp`, `main.cpp`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `GLuint shaderID = glCreateShader(shaderType);` | `this->shaderID = glCreateShader(type == ShaderType::VERTEX ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER);` |
| `std::ifstream file(shaderFile);` | `std::ifstream file(shaderFile);` |
| `if (!file.is_open()) { ... exit(-1); }` | `if (!file.is_open()) { throw std::runtime_error(std::string("Unable to open shader file ") + shaderFile); }` |
| `glShaderSource(shaderID, 1, &source, nullptr);` | `glShaderSource(this->shaderID, 1, &shaderSource, nullptr);` |
| `glCompileShader(shaderID);` | `glCompileShader(this->shaderID);` |
| `glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);` | `glGetShaderiv(this->shaderID, GL_COMPILE_STATUS, &success);` |
| `glGetShaderInfoLog(shaderID, sizeof(infoLog), nullptr, infoLog);` | `glGetShaderInfoLog(this->shaderID, sizeof(infoLog), nullptr, infoLog);` |
| `exit(1);` | `throw std::runtime_error(std::string("Shader ") + shaderFile + " failed to compile:\n" + infoLog);` |
| `GLuint shaderProgram = glCreateProgram();` | `this->shaderProgramID = glCreateProgram();` |
| `glAttachShader(shaderProgram, fragmentShader);` | `this->fragmentShader.attachItself(this->shaderProgramID);` |
| `glLinkProgram(shaderProgram);` | `glLinkProgram(this->shaderProgramID);` |
| (kontrola linkování) | `glGetProgramiv(this->shaderProgramID, GL_LINK_STATUS, &status);` |
| aplikace se nespustí a vypíše chybu | `catch (const std::exception& error) { fprintf(stderr, "ERROR: %s\n", error.what()); return EXIT_FAILURE; }` |

**Příklad:** chybějící středník v `basic.frag` → `ERROR: Shader shaders/basic.frag failed to compile:` + text chyby, aplikace skončí.

---

## 3. Uniformní proměnné
*Cvičení 3 a 4, zadání 3 · `Shader/ShaderProgram.cpp`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `glUseProgram(shaderProgram);` | `this->use();` → `glUseProgram(this->shaderProgramID);` |
| `int varLocation = glGetUniformLocation(shaderProgram, "fragmentColor");` | `GLint location = glGetUniformLocation(this->shaderProgramID, name);` |
| test na −1 (proměnná nenalezena) | `if (location != -1) { ... }` |
| `glUniform3f(varLocation, 1.0f, 0.0f, 0.0f);` | `glUniform3fv(location, 1, glm::value_ptr(value));` |
| `glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(M));` | `glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));` |
| přetížené metody pro různé typy | `setUniform(const char*, int)`, `(…, float)`, `(…, const glm::vec3&)`, `(…, const glm::mat3&)`, `(…, const glm::mat4&)` |
| `glUseProgram(0);` | `void ShaderProgram::unuse() const { glUseProgram(0); }` |
| kontrola existence proměnné | `bool hasUniform(const char* name) const { return glGetUniformLocation(...) != -1; }` |

**Příklady**
- Uniform ve shaderu chybí / nepoužívá se → `location = −1` → hodnota se nepošle, nic nespadne.
- `GL_FALSE` = netransponovat: GLM i GLSL ukládají matice po sloupcích.

---

## 4. Rotace rovnicemi
*Cvičení 3 · `shaders/clock.vert`*

| Cvičení 3 | Náš kód (`rotateHand`) |
|---|---|
| `α` (stupně → radiány) | `float angle = radians(angleDegrees);` |
| `cos(α)`, `sin(α)` | `float cosine = cos(angle);` `float sine = sin(angle);` |
| `x' = x*cos(α) - y*sin(α)` | `mat2(cosine, sine, -sine, cosine) * position.xy` → 1. složka: `cosine*x + (-sine)*y` |
| `y' = x*sin(α) + y*cos(α)` | → 2. složka: `sine*x + cosine*y` |
| `A' = [x', y']` | `position.xy = rotated;` |

`mat2(a, b, c, d)` se v GLSL plní **po sloupcích**: 1. sloupec `(a, b) = (cos, sin)`, 2. sloupec `(c, d) = (−sin, cos)`, tedy matice `| cos −sin ; sin cos |`.

Rotace kolem y ze cvičení 3 (`x' = cos·x + sin·z`, `y' = y`, `z' = −sin·x + cos·z`) v kódu rovnicemi není – dělá ji `glm::rotate` (kap. 7).

**Příklady**
- `[1, 0]`, 90° → `[0, 1]`; `[2, 1]`, 90° → `[−1, 2]`; `[1, 1]`, 45° → `[0, √2]`.
- Po směru hodinových ručiček = záporný úhel: `[1, 0]`, −90° → `[0, −1]` (proto ručičky hodin mají `-seconds * 6.0f`).
- Kolem y: `[1, 0, 0]`, 90° → `[0, 0, −1]`.

---

## 5. Skalární součin, délka, normalizace
*Přednáška 3 (slajdy 8–9) · `shaders/phong.frag`*

| Přednáška | Náš kód |
|---|---|
| `⟨x, y⟩ = x1·y1 + x2·y2 + x3·y3` | `dot(lightDir, normal)` |
| délka `√(x1² + x2² + x3²)` | `float dist = length(lights[i].position - worldPos);` |
| jednotkový vektor `x / délka(x)` | `lightDir = normalize(lights[i].position - worldPos);` · `vec3 normal = normalize(worldNormal);` |
| `cos α = ⟨x, y⟩ / (délka(x) · délka(y))` | pro jednotkové vektory rovnou `cos α = dot(lightDir, normal)` → `float dotLN = dot(lightDir, normal);` |
| záporný součin = úhel > 90° | `max(dotLN, 0.0)` |

**Příklady**
- (přednáška) `u = (1, 0)`, `v = (1, 1)`: `u·v = 1`, délky 1 a √2, `cos α = 1/√2` → **45°**.
- `(3, 4, 0)` → délka 5, jednotkový `(0.6, 0.8, 0)`.
- `(1, 2, 0) · (−2, 1, 0) = 0` → kolmé.

---

## 6. Homogenní souřadnice
*Přednáška 3 (slajdy 31–36, 42) · `shaders/lit.vert`*

| Přednáška | Náš kód |
|---|---|
| afinní bod `[x, y, z]` → `[x, y, z, 1]` (w = 1) | `vec4(position, 1.0)` |
| transformace bodu maticí 4×4 | `vec4 worldPos4 = modelMatrix * vec4(vp, 1.0);` |
| zpět do afinního `[xh/w, yh/w, zh/w]` | `worldPos = worldPos4.xyz / worldPos4.w;` |
| směr (vektor) = bod v nekonečnu, w = 0 → posun na něj nepůsobí | normálu násobíme jen `mat3` (bez posunu): `worldNormal = normalMatrix * normal;` |

| Vlastnost | euklidovský | afinní | projektivní |
|---|---|---|---|
| skalární součin, délky, úhly | ano | ne | ne |
| rovnoběžnost | ano | ano | ne |
| posun, rotace, měřítko | ano | ano | ano |
| perspektiva, body v nekonečnu | ne | ne | ano |

**Příklady**
- (přednáška) `[2, 2]`: `w = 2 → [4, 4, 2]`, `w = ½ → [1, 1, ½]`, `w = 10 → [20, 20, 10]` – stejný bod.
- `[−2, 2, 0, 2] → [−1, 1, 0]`; `[6, 3, 9, 3] → [2, 1, 3]`.
- `[2, 2, 1/100] → [200, 200]`, `[2, 2, 0]` = bod v nekonečnu.
- Vzdálenost v afinním prostoru není definovaná; euklidovsky `[1, 1, 0]` – `[4, 5, 0]` = 5.

---

## 7. Matice transformací
*Přednáška 3 (slajdy 36–41), cvičení 4 · `Transformation/*.h`, `shaders/basic.vert`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `M = glm::mat4(1.0f); // identity` | `glm::mat4 result(1.0f);` (TransformComposite) |
| `T(d)` – posun | `return glm::translate(glm::mat4(1.0f), offset);` (TransformTranslation) |
| `R(α, osa)` – rotace | `return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);` (TransformRotation) |
| `S(a, b, c)` – měřítko | `return glm::scale(glm::mat4(1.0f), scaleVec);` (TransformScale) |
| `alfa += 0.5;` (rotace v čase) | `const float angle = initialAngle + speed * static_cast<float>(glfwGetTime());` (TransformDynamicRotation) |
| `uniform mat4 modelMatrix;` | `uniform mat4 modelMatrix = mat4(1.0);` |
| `gl_Position = modelMatrix * vec4(position, 1.0);` | `gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(vp, 1.0);` |

Matice z přednášky:
```
        | 1 0 0 dx |            | a 0 0 0 |            | cos α  −sin α  0  0 |
T(d) =  | 0 1 0 dy |  S(a,b,c) = | 0 b 0 0 |   Rz(α) = | sin α   cos α  0  0 |
        | 0 0 1 dz |            | 0 0 c 0 |            |   0       0    1  0 |
        | 0 0 0 1  |            | 0 0 0 1 |            |   0       0    0  1 |
```

**Příklady**
- `T(1, 2, 3) · [1, 1, 1, 1] = [2, 3, 4, 1]`; směr `(1, 0, 0, 0)` se nezmění.
- `S(2, 1, 0.5) · [1, 1, 4, 1] = [2, 1, 2, 1]`.
- `Rz(90°) · [1, 1, 0, 1] = [−1, 1, 0, 1]`; `Ry(90°) · [1, 0, 0, 1] = [0, 0, −1, 1]`.
- Matice `diag(1, 1, 1, 5)` (přednáška 6, cvičení 7) → `[x, y, z, 5]` → `[x/5, y/5, z/5]` = zmenšení na 1/5. U `gl_Position` dělí w GPU, u osvětlení to dělá náš řádek `worldPos4.xyz / worldPos4.w`.

---

## 8. Skládání transformací (kompozit)
*Přednáška 3 (slajdy 39–43), cvičení 4 · `Transformation/TransformComposite.h`, scény*

| Přednáška / cvičení | Náš kód |
|---|---|
| `M = T · R · S` (zprava doleva: nejdřív S) | `for (Transform* t : transforms) { result = result * t->getMatrix(); }` |
| pořadí zápisu = pořadí násobení | `.translate(p).rotate(a).scale(s)` → `T · R · S` |
| návrhový vzor kompozit: list i složenina mají stejné rozhraní | `class TransformComposite : public Transform` a listy `TransformTranslation : public Transform` … obojí `getMatrix()` |
| rotace kolem bodu `M = T(a, b) · R(α) · T(−a, −b)` | `.translate(C).rotate(α).translate(−C)` (stejně se dá zapsat přes náš fluent zápis) |
| `T · R` (otočit, pak posunout) – točí se na místě | `.translate(offset).spin(45.0f, axisZ)` (scéna 1) |
| `R · T` (posunout, pak otočit) – obíhá počátek | `.spin(45.0f, axisZ).translate(offset)` (scéna 1) |
| hierarchie: Měsíc obíhá Zemi, Země Slunce | `addPivot().spin(15.0f).translate({ 5, 0, 0 })` + `add(Mesh::MOON, …).attachTo(earthOrbit).spin(70.0f).translate({ 1.2f, 0, 0 })` |
| matice rodiče se přidá zleva | `this->transforms->addFront(new TransformReference(parent.transforms));` |

**Příklady**
- (přednáška, slajd 43) `[1, 1]`, posun `(1, 0)`, rotace 90°: posun → rotace = `[−1, 2]`; rotace → posun = `[0, 1]`. Pořadí mění výsledek.
- (přednáška, slajd 40) `[5, 4]` kolem `[2, 3]` o 90°: `[3, 1] → [−1, 3] → [1, 6]`.
```
| 0 −1  5 |   | 5 |   | 1 |
| 1  0  1 | · | 4 | = | 6 |
| 0  0  1 |   | 1 |   | 1 |
```

---

## 9. Báze, inverzní rotace, kvaterniony
*Přednáška 4 (slajdy 10–14, 33–40) · v kódu jen nepřímo*

| Přednáška | Náš kód |
|---|---|
| `R⁻¹ = Rᵀ` (ortogonální matice) | normálová matice pro čistou rotaci: `transpose(inverse(R)) = R` (kap. 14) |
| souřadnice v otočené bázi `A' = Rᵀ · A` | nepoužíváme |
| Eulerovy úhly `Rz(γ) · Ry(β) · Rx(α)`, gimbal lock | `.rotate(γ, Z).rotate(β, Y).rotate(α, X)` by dalo totéž; nepoužíváme |
| kvaternion `q = (cos(θ/2), û · sin(θ/2))` | nepoužíváme (`glm::rotate` dělá matici) |

**Příklady**
- (přednáška) `A = (1, 1, 0)`, báze otočená o 90° kolem z → `A' = Rᵀ·A = (1, −1, 0)`.
- `Rz(90°) · Rz(90°)ᵀ = | 0 −1 ; 1 0 | · | 0 1 ; −1 0 | = I`.
- Kvaternion 90° kolem z = `(0.7071, 0, 0, 0.7071)`.

---

## 10. Pohledová matice a kamera
*Přednáška 4 (slajdy 15–18), cvičení 5 · `Core/Camera.cpp`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `eye` | `position` |
| `center` | `position + front` |
| `up` | `up` |
| `glm::mat4 view = glm::lookAt(eye, center, up);` | `return glm::lookAt(position, position + front, up);` |
| cvičení 5: `glm::lookAt(eye, eye + target, up)` | totéž, `target` = náš `front` |
| `v̂ = normalize(center − eye)` | `front = glm::normalize(newFront);` |
| `r̂ = normalize(v × up)` | `right = glm::normalize(glm::cross(front, worldUp));` |
| `û = r̂ × v̂` | `up = glm::normalize(glm::cross(right, front));` |
| `target.x = sin(alpha) * cos(fi)` | `newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));` |
| `target.y = cos(alpha)` | `newFront.y = sin(glm::radians(pitch));` |
| `target.z = sin(alpha) * sin(fi)` | `newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));` |
| omezit úhly | `pitch = glm::clamp(pitch, -89.0f, 89.0f);` |
| spojit s pohybem myši | `yaw += xOffset * Settings::Camera::SENSITIVITY;` `pitch += yOffset * Settings::Camera::SENSITIVITY;` |

**Vztah úhlů:** `fi` = `yaw`, `alpha` (od osy y) = `90° − pitch` (od vodorovné roviny). Proto `sin(alpha) = cos(pitch)` a `cos(alpha) = sin(pitch)` – vzorce jsou stejné.

Matice z přednášky (`lookAt` ji počítá uvnitř):
```
             |  rx  ry  rz 0 |       | 1 0 0 −eyex |
view = A·B,  A = |  ux  uy  uz 0 |,  B = | 0 1 0 −eyey |
             | −vx −vy −vz 0 |       | 0 0 1 −eyez |
             |  0   0   0  1 |       | 0 0 0   1   |
```

**Příklady**
- (přednáška, slajdy 17–18) `eye = (1, 0, 0)`, `center = 0`, `up = (0, 1, 0)`: `v̂ = (−1, 0, 0)`, `r̂ = (0, 0, −1)`, `û = (0, 1, 0)`:
```
       | 0 0 −1  0 |
view = | 0 1  0  0 |       kontrola: [0, 0, 0, 1] → [0, 0, −1, 1] (1 jednotka před kamerou)
       | 1 0  0 −1 |
       | 0 0  0  1 |
```
- yaw = −90°, pitch = 0° → `front = (0, 0, −1)`; yaw = 0° → `(1, 0, 0)`; pitch = 45° → `(0, 0.707, −0.707)`.
- Proč max. 89°: při 90° je `front = worldUp` → `cross = 0` → `normalize` dělí nulou.

---

## 11. Projekce, FOV, viewport
*Přednáška 4 (slajdy 22–32), cvičení 5 a 6 · `Core/Camera.cpp`, `Core/App.cpp`, `Utils/Constants.h`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `glm::perspective(fovy, aspect, zNear, zFar)` | `glm::perspective(glm::radians(fov), aspectRatio, Settings::Camera::NEAR_PLANE, Settings::Camera::FAR_PLANE)` |
| `fovy` (45°, 60°) | `constexpr float FOV = 45.0f;` |
| `zNear = 0.1` (ne 0) | `constexpr float NEAR_PLANE = 0.1f;` |
| `zFar = 100` | `constexpr float FAR_PLANE = 200.0f;` |
| `aspectRatio = (float)width / (float)height;` | `aspectRatio = width / height;` (`Camera::updateAspectRatio`) |
| `glViewport(0, 0, width, height);` | `glViewport(0, 0, this->framebufferWidth, this->framebufferHeight);` |
| po změně okna znovu `perspective` | `changed()` → `notify()` → scény si vezmou novou projekční matici |
| zkoušet různé FOV (cvičení 6) | kolečko: `fov = glm::clamp(fov - yOffset, 1.0f, Settings::Camera::FOV);` |
| `gl_Position = projection · view · model · pozice` | `gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(vp, 1.0);` |
| otestovat chybu při změně okna (cvičení 7) | `ResizeMode::WRONG_PROJECTION` / `WRONG_VIEWPORT` (klávesa R) |

Vzorce:
```
projekce ze středu [0, 0, f] na z = 0:   w = 1 − z/f,   x' = x/w,   y' = y/w
viewport:   x_okno = (x_ndc + 1)/2 · šířka,   y_okno = (y_ndc + 1)/2 · výška
viditelná půlvýška ve vzdálenosti d:   d · tan(fov/2)
```

**Příklady**
- `f = 2`, `[1, 1, −2]` → `w = 2` → `[0.5, 0.5]`; `[1, 1, −6]` → `w = 4` → `[0.25, 0.25]`.
- 800 × 600 → `aspect = 1.333`; okno 800 × 800 se starým aspect → koule zmáčknutá.
- NDC `(0.5, −0.5)` ve viewportu 800 × 800 → pixel `(600, 200)`.
- d = 3: fov 30° → 0.80, 45° → 1.24, 90° → 3.0.

---

## 12. Observer
*Přednáška 5, cvičení 5 · `Patterns/Subject.h`, `Patterns/Observer.h`, `Core/Camera.cpp`, `Scene/Scene.cpp`*

| Přednáška (diagram) | Náš kód |
|---|---|
| Subject | `class Camera : public Subject` |
| `observerCollection` | `std::vector<Observer*> observers;` |
| `attach(Observer)` | `void attach(Observer* observer) { this->observers.push_back(observer); }` |
| `detach(Observer)` | `void detach(Observer* observer)` |
| `notifyAll(): for observer in collection: observer.notify()` | `void notifyAll() { for (Observer* observer : observers) { observer->notify(this); } }` |
| změna stavu subjektu | `void Camera::changed() { notifyAll(); }` (volá se po pohybu, myši, zoomu, změně okna) |
| Observer | `class Scene : public Observer` |
| `notify()` u pozorovatele | `void Scene::notify(Subject* subject)` |
| pozorovatel si vezme nový stav | `context.viewMatrix = camera->getViewMatrix();` `context.projectionMatrix = camera->getProjectionMatrix();` `context.cameraPosition = camera->getEye();` |
| přihlášení k odběru | `camera->attach(this);` (`Scene::setCamera`) |

**Rozdíl:** cvičení navrhuje kameru propojit se shader programem, u nás je pozorovatel `Scene` a matice předá objektům při kreslení. Navíc `notify` posouvá baterku (cv10).

**Příklad:** W → `processKeyboard` → `changed()` → `notify()` → všech 11 scén dostane `update(camera)`.

---

## 13. Phongův osvětlovací model
*Přednáška 5 (slajdy 20–30), přednáška 6, přednáška 9 (slajd 2), cvičení 6–7 · `shaders/phong.frag`, `Material/Material.h`*

| Přednáška | Náš kód |
|---|---|
| `ra` (ambientní odrazivost) | `material.ambient` |
| `rd` (difuzní odrazivost) | `material.diffuse` |
| `rs` (zrcadlová odrazivost) | `material.specular` |
| `h` (lesklost) | `material.shininess` |
| `Id`, `Is` (barva a intenzita světla) | `lights[i].color` (= barva × intenzita, `getEmittedColor()`) |
| `n̂` | `vec3 normal = normalize(worldNormal);` |
| `l̂` (směr k světlu) | `lightDir = normalize(lights[i].position - worldPos);` |
| `ĉ` (směr ke kameře) | `vec3 viewDir = normalize(cameraPosition - worldPos);` |
| `I_ambient = Ia · ra` | `vec3 ambient = material.ambient * objectColor;` |
| `n̂ · l̂` | `float dotLN = dot(lightDir, normal);` |
| `I_diffuse = Id · rd · max(0, n̂ · l̂)` | `float diff = max(dotLN, 0.0);` `vec3 diffuse = diff * material.diffuse * objectColor;` |
| `r̂ = î − 2(n̂ · î) n̂`, kde `î = −l̂` | `vec3 reflectDir = reflect(-lightDir, normal);` |
| `max(0, r̂ · ĉ)^h` | `float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);` |
| `I_specular = Is · rs · max(0, r̂ · ĉ)^h` | `vec3 specular = spec * material.specular;` |
| `Σ` přes všechna světla | `for (int i = 0; i < lightCount; i++) { ... }` |
| `Id,i · (…) + Is,i · (…)` pro světlo i | `finalColor += att * lights[i].color * (diffuse + specular);` |
| `I = Ia·ra + Σ(…)` | `fragColor = vec4(finalColor, 1.0);` |
| ořez odlesku na odvrácené straně (cvičení 7) | `if (dotLN < 0.0) { spec = 0.0; }` |
| barva povrchu (vertex color / textura) | `vec3 objectColor = useTexture != 0 ? texture(...).rgb * surfaceColor : surfaceColor;` |

**Blinn-Phong** (`shaders/blinn.frag`):

| Přednáška | Náš kód |
|---|---|
| `ĥ = normalize(l̂ + ĉ)` | `vec3 halfwayDir = normalize(lightDir + viewDir);` |
| `max(0, n̂ · ĥ)^h` | `float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);` |

**Lambert** (`shaders/lambert.frag`) = jen řádek s `diffuse`, **ambient** (`ambient.frag`) = jen `material.ambient * objectColor`.

**Cvičení 6** (ukázka) vs. náš kód:

| Cvičení 6 | Náš kód |
|---|---|
| `float dotProduct = max(dot(normalize(lightToVector), normalize(worldNormal)), 0.0);` | `max(dotLN, 0.0)` |
| `vec4 diffuse = dotProduct * vec4(0.385, 0.647, 0.812, 1.0);` | `diff * material.diffuse * objectColor` |
| `vec4 ambient = vec4(0.1, 0.1, 0.1, 1.0);` | `material.ambient * objectColor` |
| `out_Color = ambient + diffuse;` | `fragColor = vec4(finalColor, 1.0);` |

**Příklady**
- **Lambert** (přednáška 6): `L = [−2, 2, 0, 2]`, `F = [0, 0, 0, 1]`, `n̂ = (0, 1, 0)` → `L = [−1, 1, 0]`, `l̂ = (−1/√2, 1/√2, 0)`, `n̂ · l̂ = 0.7071` → `I_diffuse = (0.7071, 0.7071, 0.7071)`.
- **Odraz** (přednáška 5): `L = [−1, 1, 0]`, `F = 0`, `n̂ = (0, 1, 0)` → `î = (1/√2, −1/√2, 0)`, `n̂ · î = −1/√2`, `r̂ = (1/√2, 1/√2, 0)`.
- **Specular**, kamera nahoře `ĉ = (0, 1, 0)`: `r̂ · ĉ = 0.7071` → h = 1: 0.7071, h = 8: 0.0625, h = 32: ≈ 0.000015.
- **Blinn**, totéž: `ĥ = (−0.3827, 0.9239, 0)`, `n̂ · ĥ = 0.9239`, h = 32 → 0.079.
- **Celé**: `ra = 0.1`, `rd = 0.8`, `rs = 0.5`, h = 1 → `0.1 + 0.566 + 0.354 = 1.02` → ořízne se na 1.0.

---

## 14. Normálová matice
*Přednáška 6 (slajdy 12–19), cvičení 7 · `Object/DrawableObject.cpp`, `shaders/lit.vert`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `M` (modelová matice) | `const glm::mat4 modelMatrix = this->transforms->getMatrix();` |
| jen lineární část 3×3 (bez posunu) | `glm::mat3(modelMatrix)` |
| `M⁻¹` | `glm::inverse(...)` |
| `N = (M⁻¹)ᵀ` | `glm::transpose(glm::inverse(glm::mat3(modelMatrix)))` |
| `glm::mat3 N = glm::transpose(glm::inverse(glm::mat3(M)));` (výpočet na CPU) | `setUniform("normalMatrix", glm::transpose(glm::inverse(glm::mat3(modelMatrix))));` |
| `mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));` (na GPU) | `uniform mat3 normalMatrix;` (jen přijmeme hotovou) |
| `n' = N · n` | `worldNormal = normalMatrix * normal;` |
| `normalize(...)` | `vec3 normal = normalize(worldNormal);` (ve fragment shaderu) |
| chyba: normála násobená modelovou maticí | `worldNormal = mat3(modelMatrix) * normal;` (ukázka byla v commitu cv7 až cv11, `lit_wrong_normals.vert`; při úklidu scén odstraněna) |

Odvození (přednáška 6):
```
nᵀ t = 0          normála je kolmá na tečnu
t' = M t,  n' = N n
(N n)ᵀ (M t) = 0
nᵀ Nᵀ M t = 0     protože (A·B)ᵀ = Bᵀ·Aᵀ
Nᵀ M = I   →   N = (M⁻¹)ᵀ
```

**Příklady**
- `M = S(2, 1, 1)`, `n̂ = (0.7071, 0.7071, 0)`, `t̂ = (0.7071, −0.7071, 0)`: `t' = (1.414, −0.707, 0)`.
  - špatně `M·n̂ = (1.414, 0.707, 0)`: `· t' = 2 − 0.5 = 1.5` ≠ 0 ✘
  - správně `N = S(0.5, 1, 1)`, `N·n̂ = (0.354, 0.707, 0)`: `· t' = 0.5 − 0.5 = 0` ✔
- Posun: `mat3(M)` posun zahodí → normála se neposune.
- Čistá rotace: `(R⁻¹)ᵀ = R` → chyba je vidět jen při nerovnoměrném měřítku (scéna 7 má `scale(0.45, 0.18, 0.25)`).

---

## 15. Útlum světla
*Přednáška 6, cvičení 7 (bod 3) · `shaders/phong.frag`, `Light/PointLight.h`*

| Cvičení 7 | Náš kód |
|---|---|
| `float attenuation(float d, float c, float l, float q)` | (počítá se přímo v cyklu) |
| `d` = vzdálenost světla a fragmentu | `float dist = length(lights[i].position - worldPos);` |
| `c` = konstantní koeficient | `lights[i].constant` ← `Attenuation::constant` |
| `l` = lineární koeficient | `lights[i].linear` ← `Attenuation::linear` |
| `q` = kvadratický koeficient | `lights[i].quadratic` ← `Attenuation::quadratic` |
| `float att = 1.0 / (c + l*d + q*d*d);` | `att = 1.0 / (lights[i].constant + lights[i].linear * dist + lights[i].quadratic * dist * dist);` |
| `return clamp(att, 0.0, 1.0);` | chybí – u nás `constant ≥ 1`, takže `att ≤ 1` vždy |
| `attenuation(dist, 1.0, 0.09, 0.032)` | `Attenuation{ 1.0f, 0.09f, 0.032f }` (baterka), `Attenuation{ 1.0f, 0.35f, 0.44f }` (světluška) |
| použití útlumu | `finalColor += att * lights[i].color * (diffuse + specular);` |

**Příklady** (`1, 0.09, 0.032`): d = 0 → 1.0; d = 1 → 0.891; d = 5 → `1/2.25 = 0.444`; d = 10 → `1/5.1 = 0.196`; d = 20 → `1/15.6 = 0.064`. Světluška d = 2 → `1/3.46 = 0.289`.

---

## 16. Více světel a typy světel
*Přednáška 9 (slajdy 3–16), cvičení 10 · `shaders/phong.frag`, `Shader/ShaderProgram.cpp`, `Light/*.h`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `#define MAX_LIGHTS 4` | `#define MAX_LIGHTS 64` (shader) a `constexpr int MAX_LIGHTS = 64;` (C++) |
| `struct light { vec4 position; vec4 diffuse; ... };` | `struct Light { int type; vec3 position; vec3 direction; vec3 color; float constant; float linear; float quadratic; float alpha; float beta; int edge; };` |
| `uniform light lights[MAX_LIGHTS];` | `uniform Light lights[MAX_LIGHTS];` |
| `numberOfLights` | `uniform int lightCount;` |
| `for (int index = 0; index < numberOfLights; index++)` | `for (int i = 0; i < lightCount; i++)` |
| `shader->send("lights[0].position", glm::vec4(...));` | `light->upload(*this, "lights[" + std::to_string(count) + "].");` → `program.setUniform((name + "position").c_str(), position);` |
| `shader->send("numberOfLights", 3);` | `this->setUniform("lightCount", count);` |
| bodové světlo: poloha + útlum | `class PointLight` – `type = 0`, `position`, `Attenuation` |
| směrové: jen směr, bez útlumu | `class DirectionalLight` – `type = 1`; shader: `lightDir = normalize(-lights[i].direction);` a `att` zůstane `1.0` |
| reflektor: poloha + směr + úhel kužele | `class SpotLight : public PointLight` – `type = 2`, `direction`, `alpha`, `beta` |
| `dot(v_light, v_fragment) > cos(úhel)` | `float dotLF = dot(normalize(lights[i].direction), -L);` (porovnání s úhly dělá `clamp` níž) |
| `cos(radians(angle))` | `alpha(glm::cos(glm::radians(outerAngleDegrees)))`, `beta(glm::cos(glm::radians(innerAngleDegrees)))` (spočítá se jednou v C++) |
| cvičení 10: `float spot = dot(normalize(spotDir), -lightVector);` | `float dotLF = dot(normalize(lights[i].direction), -L);` |
| cvičení 10: `if (spot < 0.99) { spec = 0; diff = 0; }` | za vnějším úhlem vyjde `intens = 0` → `att = 0` → diff i spec 0 |
| baterka kopíruje kameru (cvičení 10, bod 4) | `flashlight->setPosition(camera->getEye());` `flashlight->setDirection(camera->getTarget());` |
| zapnout / vypnout baterku | `flashlight->setEnabled(!flashlight->isEnabled());` (klávesa F); vypnutá se nepošle: `if (!light->isEnabled() ...) continue;` |
| světlušky, náhodný pohyb | `firefly.light->setPosition(position + toTarget / distance * step);`, nový cíl `randomFireflyPoint()` |
| měkký okraj: `intens = (dotLF - alpha) / (beta - alpha);` | `intens = clamp((dotLF - alpha) / (beta - alpha), 0.0, 1.0);` |
| `alpha` = cos vnějšího úhlu (za ním tma) | `float alpha = lights[i].alpha;` ← `outerAngleDegrees` (baterka 15°) |
| `beta` = cos vnitřního úhlu (uvnitř naplno) | `float beta = lights[i].beta;` ← `innerAngleDegrees` (baterka 10°) |
| `intens = clamp(intens, 0.0, 1.0);` | `clamp(…, 0.0, 1.0)` ve stejném řádku |
| intenzita násobí příspěvek světla | `att *= intens;` → `finalColor += att * lights[i].color * (diffuse + specular);` |
| UBO `layout (std140) uniform LightBuffer` | nemáme (posíláme po jednom) |

**Příklady**
- Směrové `(0, −1, 0)` na vodorovnou zem `n̂ = (0, 1, 0)`: `l̂ = (0, 1, 0)`, `n̂ · l̂ = 1` všude.
- Baterka 10° / 15° → `beta = 0.985`, `alpha = 0.966`, míří `(0, 0, −1)`: směr `(0.1, 0, −1)` → `dotLF = 0.995` → `(0.995 − 0.966)/0.019 = 1.5` → `clamp` 1.0 (naplno); `dotLF = 0.975` → `0.47` (napůl); `(0.3, 0, −1)` → `0.958` → záporné → 0 (tma).
- Měkký okraj (přednáška 9): `alpha = 0.5`, `beta = 0.6`: `0.9 → 4 → 1.0`, `0.55 → 0.5`; jedna mez `(0.9 − 0.5)/(1 − 0.5) = 0.8`.
- Noční les: měsíc + 6 světlušek + baterka = 8 = `MAX_LIGHTS`; baterka vypnutá → `lightCount = 7`.

---

## 17. Textury
*Přednáška 7, cvičení 8, zadání 8 · `Texture/Texture.cpp`, `Object/DrawableObject.cpp`, `shaders/lit.vert`, `shaders/phong.frag`*

| Přednáška / cvičení | Náš kód |
|---|---|
| načtení obrázku (stb_image) | `stbi_load(...)` v `Texture::loadImage` |
| obrázek má y shora, uv zdola | `stbi_set_flip_vertically_on_load(flipVertically);` |
| aktivní texturovací jednotka | `glActiveTexture(GL_TEXTURE0 + this->unit);` |
| `glGenTextures`, `glBindTexture(GL_TEXTURE_2D, …)` | `glGenTextures(1, &this->textureID);` `glBindTexture(GL_TEXTURE_2D, this->textureID);` |
| `glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, ...)` (úroveň 0) | `glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);` |
| další úrovně mipmap ručně (`glTexImage2D(…, 1, …)`, `2`, …) | `glGenerateMipmap(GL_TEXTURE_2D);` |
| `glTexParameteri(… GL_REPEAT);` | `glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);` (a `_T`) |
| filtrování | `GL_LINEAR_MIPMAP_LINEAR` (zmenšení), `GL_LINEAR` (zvětšení) |
| uv souřadnice ve vrcholu (`plainTexture[]`) | `layout (location = 3) in vec2 uv;` |
| uv mimo ⟨0, 1⟩ → opakování | `texCoord = uv * textureScale;` |
| sampler = číslo jednotky | `setUniform("textureUnitID", this->textureValue->getUnit());` |
| barva z textury | `texture(textureUnitID, texCoord).rgb * surfaceColor` |
| více modelů s různými texturami (zadání 8b) | každá textura má vlastní jednotku (`takeNextUnit()`) |

Vzorce: `pixel ≈ (u · šířka, v · výška)`; `GL_REPEAT: u' = u − floor(u)`; počet úrovní mipmap `= floor(log2(max(šířka, výška))) + 1`.

**Příklady**
- 512 × 256, uv `(0.75, 0.5)` → pixel `(384, 128)`.
- `GL_REPEAT`: 2.3 → 0.3; −0.25 → 0.75.
- `texture(file, 10)` → uv `(1, 1)` → `(10, 10)` → 10 opakování.
- 64 × 64 → 7 úrovní mipmap, 1024 × 512 → 11.

---

## 18. Skybox
*Přednáška 7, cvičení 8, zadání 8c · `shaders/skybox.vert`, `Object/SkyboxObject.h`, `Texture/CubemapTexture.cpp`*

| Přednáška / cvičení | Náš kód |
|---|---|
| 6 obrázků (cubemapa) | `posx/negx/posy/negy/posz/negz.jpg` → `GL_TEXTURE_CUBE_MAP` |
| vzorkuje se směrem ze středu krychle | `direction = position;` (vertex shader) |
| skybox se s kamerou neposouvá, jen otáčí | `mat4(mat3(viewMatrix))` – zahodí posun |
| projekce | `gl_Position = projectionMatrix * mat4(mat3(viewMatrix)) * vec4(position, 1.0);` |
| je za vším, nezapisuje hloubku | `glDepthMask(GL_FALSE);` … `glDepthMask(GL_TRUE);` |
| kreslí se první | `if (skybox) { ... skybox->draw(context); }` před ostatními objekty v `Scene::draw` |
| bez švů na hranách | `GL_CLAMP_TO_EDGE` + `glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);` |

**Příklady**
- Kamera v `[0, 0, 3]`: `view = T(0, 0, −3)` → `mat3(view) = I` → skybox se při chůzi nehne.
- Směr `(0.2, 0.9, −0.1)` → největší je y > 0 → strana `posy`.

---

## 19. Z-buffer a stencil buffer
*Přednáška 8, cvičení 7 a 9 · `Core/App.cpp`, `Scene/Scene.cpp`*

| Přednáška / cvičení | Náš kód |
|---|---|
| `glEnable(GL_DEPTH_TEST);` | `glEnable(GL_DEPTH_TEST);` (`App::App`) |
| `glClear(GL_COLOR_BUFFER_BIT \| GL_DEPTH_BUFFER_BIT);` | `glClear(GL_COLOR_BUFFER_BIT \| GL_DEPTH_BUFFER_BIT \| GL_STENCIL_BUFFER_BIT);` |
| `glEnable(GL_STENCIL_TEST);` | `glEnable(GL_STENCIL_TEST);` |
| `glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);` | `glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);` |
| `for (All DrawableObjects) {` | `for (DrawableObject* object : objects) {` |
| `glStencilFunc(GL_ALWAYS, drawableObject.getID(), 0xFF);` | `glStencilFunc(GL_ALWAYS, object->getId(), 0xFF);` |
| `drawArray(...);` | `object->draw(context);` |
| stencil 8 bitů → ID 0–255 | `for (int id = 1; id <= 255; id++) { if (!find(id)) return id; }` (`findFreeId`) |
| pozadí = 0 | `glStencilFunc(GL_ALWAYS, 0, 0xFF);` před skyboxem |
| každý model má unikátní ID (zadání 9 1a) | `object->setId(findFreeId());` v `Scene::add` |

**Příklady**
- Z-buffer má 0.6; fragment 0.4 → blíž → zapíše se; fragment 0.7 → zahodí se.
- 8 bitů = 256 hodnot, 0 je pozadí → 255 objektů.
- `GL_REPLACE` jen když projde hloubkový test → ve stencilu je ID předního (viditelného) objektu.

---

## 20. Picking a unProject
*Přednáška 8, cvičení 9, zadání 9 · `Core/App.cpp` (`processClick`)*

| Cvičení 9 | Náš kód |
|---|---|
| `GLint x = (GLint)cursor.x;` | `const GLint x = static_cast<GLint>(this->clickX * this->framebufferWidth / windowWidth);` |
| `GLint y = (GLint)cursor.y;` | `const GLint y = static_cast<GLint>(this->clickY * this->framebufferHeight / windowHeight);` |
| `int newy = camera->getResolution().y - y;` | `const GLint newY = this->framebufferHeight - 1 - y;` |
| `GLbyte color[4]; GLfloat depth; GLuint index;` | `GLubyte color[4]; GLfloat depth; GLuint index;` |
| `glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);` | `glReadPixels(x, newY, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);` |
| `glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);` | `glReadPixels(x, newY, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);` |
| `glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);` | `glReadPixels(x, newY, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);` |
| `printf("Clicked on pixel ...")` | `printf("Clicked on pixel %d, %d, color %02x%02x%02x%02x, depth %f, stencil index %u\n", ...);` |
| `glm::vec3 screenX = glm::vec3(x, newy, depth);` | `const glm::vec3 screenPoint(static_cast<float>(x), static_cast<float>(newY), depth);` |
| `glm::vec4 viewPort = glm::vec4(0, 0, getResolution().x, getResolution().y);` | `const glm::vec4 viewport(0.0f, 0.0f, (float)framebufferWidth, (float)framebufferHeight);` |
| `glm::mat4 view; glm::mat4 projection;` | `this->camera.getViewMatrix()`, `this->camera.getProjectionMatrix()` |
| `glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);` | `const glm::vec3 worldPosition = glm::unProject(screenPoint, camera.getViewMatrix(), camera.getProjectionMatrix(), viewport);` |
| `scena->setSelect(index-1);` | `this->currentScene->onClick(this->clickMode, static_cast<int>(index), worldPosition);` |
| na zadaný bod vložit model (zadání 9 2b) | `add(Mesh::TREE, Shading::PHONG).translate(position)` (`ForestScene::plantTree`) |
| přepínání vkládání / výběru klávesou (zadání 9 3c) | `case GLFW_KEY_M: this->app->cycleClickMode();` |

**Rozdíly:** `− 1` (pixely od 0 do výška − 1); přepočet okno → framebuffer kvůli HiDPI; klik se zpracuje po vykreslení a před `swapBuffers`.

Co dělá `unProject` uvnitř:
```
x_ndc = 2·x/šířka − 1,   y_ndc = 2·y/výška − 1,   z_ndc = 2·hloubka − 1
[X, Y, Z, W] = (projection · view)⁻¹ · [x_ndc, y_ndc, z_ndc, 1]
bod = [X/W, Y/W, Z/W]
```

**Příklady**
- 800 × 800, klik `(600, 200)` → `newy = 600` (cvičení), u nás 599.
- `view = projection = I`, klik `(600, 200)`, hloubka 0.5 → `(0.5, 0.5, 0)` v NDC = ve světě `[0.5, 0.5, 0]`.
- Klik do nebe: hloubka 1.0, stencil 0 → nic se nevybere ani nevloží.

---

## 21. Parametrická přímka, pohyb po úsečce
*Přednáška 9 (slajdy 17–19), zadání 9 bod 3 · `Transformation/TransformLineMovement.h`, `Scene/ForestScene.cpp`*

| Přednáška 9 | Náš kód |
|---|---|
| `A`, `B` | `start`, `end` (body z kliknutí: `pathStart`, `position`) |
| `P(t) = A + (B − A)·t` | `const glm::vec3 position = start + t * (end - start);` |
| `glm::vec3 point = A + (B - A) * t;` | totéž |
| `t ∈ ⟨0, 1⟩` pro úsečku | `const float t = phase <= 1.0f ? phase : 2.0f - phase;` (vždy 0…1) |
| `t += delta;` | `const float elapsed = (float)(glfwGetTime() - startTime);` `phase = std::fmod(elapsed / secondsPerTrip, 2.0f);` |
| `if (t >= 1.0f \|\| t <= 0.0f) delta *= -1;` | `2.0f - phase` pro `phase > 1` (cesta zpět) |
| posun tělesa do bodu P(t) | `return glm::translate(glm::mat4(1.0f), position);` |
| rychlost | `secondsPerTrip = glm::max(glm::length(position - pathStart) / speed, 0.5f);` |
| kliknutím na pohybující se model ho smazat (zadání 9 3b) | `else if (takeFrom(movingModels, object)) { remove(object); ... }` |

**Rozdíl:** t se nepřičítá po snímcích, ale počítá z času → rychlost nezávisí na FPS.

**Příklady**
- `A = [0, 0, 0]`, `B = [4, 2, 0]`: t = 0.25 → `[1, 0.5, 0]`, t = 0.5 → `[2, 1, 0]`, t = 1.5 → `[6, 3, 0]` (mimo úsečku). Kontrola `(1 − t)A + tB`: `0.25 · [4, 2, 0] = [1, 0.5, 0]`.
- `A = [1, 2, 3]`, `B = [3, −2, 3]`, t = 0.75 → `[2.5, −1, 3]`.
- Leží `[3, 1.5, 0]` na úsečce `[0,0,0]–[4,2,0]`? `t = 3/4 = 1.5/2 = 0.75` ∈ ⟨0, 1⟩ → ano.
- `secondsPerTrip = 2`: čas 1 s → phase 0.5 → t = 0.5; 3 s → phase 1.5 → t = 0.5 (zpět); 4 s → t = 0.

---

## 22. Hodiny
*Cvičení 5 · `Object/ClockDrawableObject.h`, `shaders/clock.vert`*

| Vzorec | Náš kód |
|---|---|
| sekundy `s` | `const float seconds = static_cast<float>(localTime.tm_sec);` |
| minuty `m + s/60` | `const float minutes = static_cast<float>(localTime.tm_min) + seconds / 60.0f;` |
| hodiny `h mod 12 + m/60` | `const float hours = static_cast<float>(localTime.tm_hour % 12) + minutes / 60.0f;` |
| sekundová ručička `6° · s`, po směru = záporně | `redHandAngle = -seconds * 6.0f;` |
| minutová `6° · m` | `greenHandAngle = -minutes * 6.0f;` |
| hodinová `30° · h` | `blueHandAngle = -hours * 30.0f;` |
| rotace ručičky (kap. 4) | `position = rotateHand(position, redHandAngle);` |
| jeden draw call (cvičení 5) | ručička se pozná podle barvy vrcholu: `if (vertexColor.r > 0.9 && vertexColor.g < 0.1 && vertexColor.b < 0.1)` |

**Příklady:** 3:15:30 → sekundová 180°, minutová `6 · 15.5 = 93°`, hodinová `30 · 3.258 = 97.75°`. 6:00:00 → hodinová 180°.

---

## 23. Barva podle ID vrcholu
*Cvičení 5 · `shaders/lit.vert`*

| Cvičení 5 | Náš kód |
|---|---|
| `if(gl_VertexID>36443) color = vec3(0.f, 1.f, 0.f);` | `surfaceColor = gl_VertexID > 36443 ? objectColor : ...` (listy, barva z `treeColors`) |
| `else color = vec3(1.f, 0.f, 0.f);` | `... : vec3(0.36, 0.18, 0.07);` (kmen, hnědá) |
| `float shade = 0.3 + 0.7 * abs(normal.y);` | **nemáme** – listy osvětluje Phong |

**Příklady:** vrchol 100 → kmen, vrchol 40000 → listy. `shade`: `|n_y| = 0` → 0.3, `0.5` → 0.65, `1` → 1.0 (obecně ⟨0, 1⟩ → ⟨a, b⟩: `a + (b − a)·x`).

---

## 24. Jen teorie (v kódu není)

| Přednáška | Stručně |
|---|---|
| Cook-Torrance (7) | model mikroplošek: `D` rozložení orientací (drsnost), `F` Fresnel (`F0` při kolmém dopadu), `G = G1(n̂·l̂) · G1(n̂·ĉ)` zastínění |
| Kajiyova rovnice (9) | odchozí světlo = vyzářené + integrál přes polokouli (BRDF · dopadající světlo · cos úhlu); Phong je hrubé zjednodušení |
| Stínování (5) | konstantní (barva na plošku), Gouraud (osvětlení ve vrcholech), Phong (interpolace normály, osvětlení na fragment – to děláme my) |
| Draw call (4) | každé `glDrawArrays` stojí režii; 100 objektů = 100 draw callů |
| AI (3) | jen na věci mimo probíranou látku (např. modely), musí být označené |
