# Kontrola projektu podle cvičení

Postup: bereme jedno cvičení po druhém. U každého bodu je:
- **Zadání / cvičení / přednáška** – o co jde, vlastními slovy, a odkaz na přesné místo ve zdroji (`Zadani.txt:řádek`, `Cviceni.txt:řádek`, číslo slajdu v `Přednášky/ZPG_Prednaska_N.pdf`). Původní znění si otevřeš kliknutím na odkaz.
- **Jak to máme** – co přesně dělá náš kód, s výřezem kódu a odkazem na soubor a řádek.
- **Stav** a **manuální testy** k odškrtávání `[x]`.

Klávesy: `1`–`9`, `0` scény · `←` `→` přepínání · `WASD` + `Space`/`Shift` pohyb · pravé tlačítko = rozhlížení · kolečko = zoom · `R` resize režim · `M` režim kliknutí · `F` baterka · `Esc` konec.

> **Pozor:** kontrola popisuje stav projektu v době jednotlivých cvičení (12 scén). Při úklidu scén jsme odstranili testovací scény (trojúhelníky T·R / R·T, login, normály, odlesk, textury), tři barevné shadery, klávesy `R` a `0` a chybné varianty shaderů. Dnes má projekt 7 scén: `1` základy (trojúhelník, čtverec, koule), `2` les, `3` sluneční soustava, `4` osvětlovací modely, `5` noční les, `6` učebna, `7` trať. Testy k odstraněným scénám jdou ověřit jen v commitech cv2 až cv11 na větvi `lekce`.

---

## Cvičení 1 – knihovny

### 1.1 Knihovny GLFW, GLM, GLAD (Assimp)
- **Cvičení:** [Cviceni.txt:52](Cviceni.txt:52) – seznam knihoven a `.lib` souborů, které se linkují (`opengl32.lib`, `glu32.lib`, `glfw3.lib`); dnes vyzkoušet aspoň GLFW a GLM.
- **Jak to máme:** hlavičky v `Dependencies/include`, knihovny v `Dependencies/lib`. V projektu se na ně odkazuje přes `$(SolutionDir)`, ne absolutní cestou:
  - [ZPG2026.vcxproj:80](ZPG2026/ZPG2026.vcxproj:80) `AdditionalIncludeDirectories = $(SolutionDir)Dependencies\include`
  - [ZPG2026.vcxproj:85](ZPG2026/ZPG2026.vcxproj:85) `AdditionalLibraryDirectories = $(SolutionDir)Dependencies\lib`
  - [ZPG2026.vcxproj:86](ZPG2026/ZPG2026.vcxproj:86) linkuje `glfw3.lib; opengl32.lib; glu32.lib; assimp-vc145-mt.lib`
  - [ZPG2026.vcxproj:92](ZPG2026/ZPG2026.vcxproj:92) po buildu se `.dll` (Assimp) zkopírují vedle `.exe` – to je ta „dynamická“ část knihovny z cvičení, `.lib` je statická.
  - GLAD nemáme jako „header only“ s `#define GLAD_GL_IMPLEMENTATION`, ale jako vygenerovaný soubor `Dependencies Sources/gl.c`, který se překládá s projektem (cvičení připouští obě varianty, [Cviceni.txt:136](Cviceni.txt:136)).
- **Stav:** hotovo.

### 1.2 Relativní vs. absolutní cesta
- **Cvičení:** [Cviceni.txt:96](Cviceni.txt:96) – místo `D:\...` používat cesty relativní k projektu.
- **Jak to máme:** knihovny přes `$(SolutionDir)`, soubory za běhu relativně k pracovnímu adresáři projektu: `"shaders/basic.vert"`, `"models/shrek.obj"`, `"textures/T_EB408.png"`.
- **Stav:** hotovo.

**Testy**
- [x] T1.1 Čistý build (Build → Rebuild Solution, Debug x64) projde bez chyb.

---

## Cvičení 2 / Zadání 2 – programovatelný řetězec, VBO + VAO, shadery

Teorie: přednáška 2 – fixní vs. programovatelný řetězec (slajdy 5–12), shader program (slajdy 17–20), VBO + VAO (slajdy 27–33), vykreslovací smyčka (slajd 37).

### Bod 1 – GLAD, vertex + fragment shader, VBO + VAO, trojúhelník
- **Zadání:** [Zadani.txt:3](Zadani.txt:3) – přejít na programovatelnou pipeline s vertex a fragment shaderem, použít GLAD, modely přes VBO + VAO, vykreslit trojúhelník.
- **Cvičení:** inicializace GLAD [Cviceni.txt:183](Cviceni.txt:183), VBO + VAO a `glVertexAttribPointer` [Cviceni.txt:208](Cviceni.txt:208), smyčka `while` [Cviceni.txt:283](Cviceni.txt:283).
- **Přednáška 2:** VBO je kus paměti na grafické kartě s daty vrcholů, VAO říká, jak data ve VBO číst (slajd 27); model = VBO + VAO (slajd 28).
- **Jak to máme:**
  - GLAD načte adresy funkcí OpenGL po vytvoření kontextu, stejně jako ve cvičení – [App.cpp:34](ZPG2026/Core/App.cpp:34):
    ```cpp
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        throw std::runtime_error("Failed to initialize GLAD.");
    }
    ```
  - Třída `Model` = VBO + VAO, přesně jako „Model – kombinace VBO + VAO“ ze cvičení – [Model.cpp:13](ZPG2026/Model/Model.cpp:13):
    ```cpp
    glGenBuffers(1, &this->VBO);                       // VBO: data vrcholů na GPU
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, floatCount * sizeof(float), vertices, GL_STATIC_DRAW);
    glGenVertexArrays(1, &this->VAO);                  // VAO: jak data číst
    glBindVertexArray(this->VAO);
    this->enableAttribute(0, 3, floats, 0);            // lokace 0 = pozice
    ```
    Rozdíl proti cvičení: cvičení má napevno `6 * sizeof(float)` (pozice + barva). My máme `VertexLayout`, protože modely mají různé formáty (pozice+normála, pozice+normála+barva, pozice+normála+uv). `enableAttribute` je jen zabalené `glEnableVertexAttribArray` + `glVertexAttribPointer` se stejnými parametry jako ve cvičení (index, počet složek, `GL_FLOAT`, `GL_FALSE`, stride, offset) – [Model.cpp:60](ZPG2026/Model/Model.cpp:60).
  - Vykreslení: `ShaderProgram::use()` (= `glUseProgram`), `Model::draw()` (= `glBindVertexArray` + `glDrawArrays(GL_TRIANGLES, 0, vertexCount)`) – [DrawableObject.cpp:115](ZPG2026/Object/DrawableObject.cpp:115), [Model.cpp:66](ZPG2026/Model/Model.cpp:66).
  - Smyčka jako ve cvičení: `glClear` → vykreslení → `swapBuffers` → `glfwPollEvents` – [App.cpp:66](ZPG2026/Core/App.cpp:66). Pořadí je jen jinak: události bereme na začátku snímku, ne na konci (na funkci to vliv nemá).
  - Z-buffer `glEnable(GL_DEPTH_TEST)` – [App.cpp:43](ZPG2026/Core/App.cpp:43).
- **Stav:** hotovo, trojúhelník je ve scéně 1 i 2.

### Bod 2 – chyba v shaderu → aplikace se nespustí a vypíše chybu
- **Zadání:** [Zadani.txt:4](Zadani.txt:4).
- **Cvičení:** funkce `createShaderFromFile` [Cviceni.txt:228](Cviceni.txt:228) – po `glCompileShader` zkontrolovat `GL_COMPILE_STATUS`, vypsat `glGetShaderInfoLog` a skončit. Přednáška 2, slajd 20.
- **Jak to máme:** stejný postup, jen místo `exit(1)` vyhodíme výjimku, aby se uklidilo a chybu vypsal `main` – [Shader.cpp:28](ZPG2026/Shader/Shader.cpp:28):
  ```cpp
  glCompileShader(this->shaderID);
  GLint success;
  glGetShaderiv(this->shaderID, GL_COMPILE_STATUS, &success);
  if (!success) {
      char infoLog[1024];
      glGetShaderInfoLog(this->shaderID, sizeof(infoLog), nullptr, infoLog);
      glDeleteShader(this->shaderID);
      throw std::runtime_error(std::string("Shader ") + shaderFile + " failed to compile:\n" + infoLog);
  }
  ```
  Navíc kontrolujeme i linkování programu (`GL_LINK_STATUS`) – [ShaderProgram.cpp:29](ZPG2026/Shader/ShaderProgram.cpp:29) – a neotevřený soubor – [Shader.cpp:17](ZPG2026/Shader/Shader.cpp:17). Výjimku chytí [main.cpp:18](ZPG2026/main.cpp:18) a vypíše `ERROR: ...`.
  Všechny scény se staví hned při startu, takže chyba v jakémkoli shaderu ukončí aplikaci před otevřením první scény.
- **Stav:** hotovo.

### Bod 3 – čtverec, čtvrtý vrchol žlutý
- **Zadání:** [Zadani.txt:5](Zadani.txt:5), stejný úkol už v [Cviceni.txt:112](Cviceni.txt:112). Ve vzorovém souhrnu je žlutá v RGB jako (1, 1, 0) – [Zadani.txt:21](Zadani.txt:21).
- **Jak to máme:** čtverec = 2 trojúhelníky = 6 vrcholů (pozice x, y, z + barva r, g, b). Čtvrtý vrchol (vpravo nahoře) má barvu `1, 1, 0` – [rectangle.h:22](ZPG2026/models/rectangle.h:22):
  ```cpp
  -0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f,   // červený
  -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,   // zelený
   0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,   // modrý
  -0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
   0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
   0.5f,  0.5f, 0.0f, 1.0f, 1.0f, 0.0f    // 4. vrchol – žlutý (1, 1, 0)
  ```
  Kreslí se ve scéně 2 – [BallScene.cpp:15](ZPG2026/Scene/BallScene.cpp:15).
  Barva jde v datech na místo normály (lokace 1). `basic.frag` dělá `abs(vertexNormal)`, takže barvu vykreslí beze změny.
- **Stav:** doplněno 18. 11. (model existoval, ale žádná scéna ho nekreslila).

### Bod 4 – přiložené modely (kulička)
- **Zadání:** [Zadani.txt:6](Zadani.txt:6).
- **Jak to máme:** `models/sphere.h` (učitelův soubor, needitujeme) → `Mesh::SPHERE` v [ModelFactory.cpp](ZPG2026/Model/ModelFactory.cpp) → scéna 2 uprostřed [BallScene.cpp:16](ZPG2026/Scene/BallScene.cpp:16). Barva podle normál (`basic.frag`).
- **Stav:** hotovo.

### Bod 5 – více modelů s více shader programy najednou
- **Zadání:** [Zadani.txt:7](Zadani.txt:7) – shader programy se můžou lišit třeba barvou ve fragment shaderu.
- **Jak to máme:** tři fragment shadery s pevnou barvou `basic_red.frag`, `basic_green.frag`, `basic_blue.frag`, všechny se stejným `basic.vert`. Výběr přes `ShaderFactory` – [ShaderFactory.cpp:12](ZPG2026/Shader/ShaderFactory.cpp:12):
  ```cpp
  case Shading::RED:   return new ShaderProgram("shaders/basic.vert", "shaders/basic_red.frag");
  case Shading::GREEN: return new ShaderProgram("shaders/basic.vert", "shaders/basic_green.frag");
  case Shading::BLUE:  return new ShaderProgram("shaders/basic.vert", "shaders/basic_blue.frag");
  ```
  Každý `DrawableObject` má vlastní shader program a před kreslením si ho zapne (`use()`), takže v jedné scéně (2, dolní řada) se střídají 4 různé programy.
- **Stav:** doplněno 18. 11. (shadery existovaly, ale nebyly použité).

### Bod 6 – relativní cesty
- **Zadání:** [Zadani.txt:8](Zadani.txt:8). Viz 1.2.
- **Stav:** hotovo.

### Objektový návrh
- **Cvičení:** [Cviceni.txt:309](Cviceni.txt:309) a [Cviceni.txt:344](Cviceni.txt:344) – předělat kód do tříd tak, aby každá třída podle názvu odpovídala za svou část (aplikace, shadery, modely…). Vzorový `main` vytvoří `Application` a zavolá inicializaci, shadery, modely a `run` – [Cviceni.txt:327](Cviceni.txt:327).
- **Jak to máme:**

  | Třída | Zodpovědnost |
  |---|---|
  | `App` | inicializace GLFW + GLAD, seznam scén, hlavní smyčka |
  | `Window` | okno GLFW |
  | `Controller` | všechny vstupy (klávesy, myš) |
  | `Shader` | jeden shader ze souboru, kompilace |
  | `ShaderProgram` | spojení vertex + fragment shaderu, uniformy |
  | `ShaderFactory` | který soubor shaderu patří ke kterému typu `Shading` |
  | `Model` | VBO + VAO, `draw()` |
  | `ModelFactory` | který model patří ke kterému `Mesh` |
  | `DrawableObject` | model + shader + transformace + materiál |
  | `Scene` | seznam objektů a světel jedné scény |

  `main` je kratší než vzor: `App app; app.run();` – inicializace je v konstruktoru `App` a „createShaders/createModels“ dělá `App::buildScenes` – [main.cpp](ZPG2026/main.cpp), [App.cpp:104](ZPG2026/Core/App.cpp:104).
- **Výpis verzí** jako ve cvičení [Cviceni.txt:190](Cviceni.txt:190) – [App.cpp:92](ZPG2026/Core/App.cpp:92).
- **Stav:** hotovo.

### Testy cvičení 2
- [x] T2.1 Po spuštění konzole vypíše `OpenGL Version`, `Vendor`, `Renderer`, `GLSL`, `Using GLFW`, `Texture units` a seznam scén.
- [x] T2.2 Klávesa `2`: vlevo nahoře trojúhelník s vrcholy červený / zelený / modrý a plynulým přechodem mezi nimi.
- [x] T2.3 Klávesa `2`: vpravo nahoře čtverec, rohy červený (vlevo nahoře), zelený (vlevo dole), modrý (vpravo dole), **žlutý (vpravo nahoře)**.
- [x] T2.4 Klávesa `2`: uprostřed kulička obarvená podle normál (nahoře zelená, do stran červená, k nám modrá).
- [x] T2.5 Klávesa `2`: dole tři jednobarevné trojúhelníky – červený, zelený, modrý (tři různé shader programy v jedné scéně). Pod nimi podpis.
- [ ] T2.6 Chyba v shaderu: v `shaders/basic_red.frag` smaž středník na konci řádku s `FragColor`, spusť. Konzole vypíše `ERROR: Shader shaders/basic_red.frag failed to compile:` + text chyby a aplikace skončí. Středník vrať.
- [ ] T2.7 Chybějící soubor: přejmenuj `shaders/basic_blue.frag`, spusť → `ERROR: Unable to open shader file shaders/basic_blue.frag`. Vrať název.
- [ ] T2.8 (úkol ze cvičení [Cviceni.txt:343](Cviceni.txt:343), nepovinné) V `shaders/basic.vert` dočasně změň `vec4(vp, 1.0)` na `vec4(0.5 * vp + vec3(0.1, -0.3, 0.0), 1.0)` → objekty se shaderem `basic.vert` jsou poloviční a posunuté. Vrať zpět.
