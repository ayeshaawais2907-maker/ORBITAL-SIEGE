# Orbital Siege

A 2D top-down, vertically scrolling, wave-based space shooter in C++17 with SFML 2.6.
OOP Lab semester project - Ali Muavia (BCSF25M501), Mahnoor (BCSF25M517), Ayesha Awais (BCSF25M523).

## Team and work split
| Member | Roll number | Responsibility | Folders |
|---|---|---|---|
| Mahnoor | BCSF25M517 | Foundation: value types and templates, entities and hazards, weapons, saving | `src/core`, `src/entities`, `src/weapons`, `src/save` |
| Ali Muavia | BCSF25M501 | Gameplay: ships, enemies and movement strategies, world rules | `src/ships`, `src/enemies`, `src/world` |
| Ayesha Awais | BCSF25M523 | Presentation and app: renderer, audio, game loop and screens, assets, tools, README | `src/graphics`, `src/audio`, `src/game`, `src/main.cpp`, `assets`, `tools` |

Repository: https://github.com/ayeshaawais2907-maker/ORBITAL-SIEGE

## Requirements
- Visual Studio 2022 (Desktop development with C++), C++17
- **SFML 2.6.2** (Visual C++ 17 (2022) - 64-bit) from sfml-dev.org. Modules used: graphics, window, system, **audio**.

## Build (Visual Studio 2022)
1. Create an **Empty Project** (x64). Add every `.h`/`.cpp` file under `src/` (keep the folder structure; in Solution
   Explorer turn on *Show All Files*, right-click `src` > *Include In Project*). Includes use relative paths, so no
   extra include directory is needed for our own code.
2. Project Properties (Configuration: All, Platform: x64):
   - C/C++ > Language > C++ Language Standard: **ISO C++17**
   - C/C++ > General > Additional Include Directories: `<SFML>\include`
   - Linker > General > Additional Library Directories: `<SFML>\lib`
3. Linker > Input > Additional Dependencies:
   - **Debug:** `sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib;sfml-audio-d.lib;`
   - **Release:** `sfml-graphics.lib;sfml-window.lib;sfml-system.lib;sfml-audio.lib;`
4. Copy DLLs from `<SFML>\bin` next to the .exe (`x64\Debug`): `sfml-graphics-d-2.dll`, `sfml-window-d-2.dll`,
   `sfml-system-d-2.dll`, `sfml-audio-d-2.dll` and **`openal32.dll`** (Release: the same without `-d`).
5. Copy the `assets` folder into the project folder (next to the `.vcxproj`). Run with Ctrl+F5.
   The console prints how many sprites and sounds were found. Missing sprites fall back to shapes and missing sounds
   are skipped, so the game still runs.

CMake alternative: open the folder in VS (or run cmake) and set `SFML_DIR` to `<SFML>\lib\cmake\SFML`.

## Controls
W/A/S/D or arrows move - Space fire - Shift special ability - 1/2/3 switch weapon - Esc/P pause.
Menus work with keyboard (arrows/Enter, Left/Right changes a value) or mouse (hover + click).

## Gameplay
- **Campaign:** 9 waves, a boss ends waves 3, 6 and 9 (defeating the final boss wins).
- **Endless:** waves scale forever, a boss every 5th wave; scores go to the high-score table.
- **Ships:** Fighter (balanced, Overcharge), Tank (slow, 180 hull, Bulwark invulnerability), Interceptor (fast, fragile, Blink Dash).
- **Enemies:** Scout (zig-zag or chasing), Bomber (loops, spread shots), Sniper (hovers, aimed laser), Boss (3 phases).
- **Hazards:** asteroid fields (from wave 2) and gravity wells (from wave 4) that bend ships and projectiles.
- **Loot and upgrades:** salvage always drops; shields, rapid fire and repair kits sometimes. Between waves spend salvage on
  Hull Plating, Engines, Weapon Power and Reactor.
- **Audio:** sound effects for weapons, explosions, hits, pickups, upgrades and menus, plus menu and battle music
  (both toggleable in Settings). High scores and settings are saved next to the exe.

## Project structure (one class per header/source file)
| Folder | Contents |
|---|---|
| `src/core` | `Vec2`, `Color`, `Stats`, `Config`, `Random`, `ObjectPool<T>`, `ResourceManager<T>`, exceptions, `Health`, `Inventory`, `Upgrade`, `Score` |
| `src/entities` | `ICollidable`, abstract `Entity`, `Projectile` (pooled), `Asteroid`, `GravityWell`, `ProjectileSpawner` |
| `src/weapons` | abstract `Weapon`; `Blaster`, `SpreadShot`, `HomingMissile`, `Laser` |
| `src/ships` | abstract `Ship`, `PlayerShip`, `ShipClass`, abstract `PowerUp` (`Shield`, `RapidFire`, `RepairKit`, `SalvageDrop`) |
| `src/enemies` | abstract `MovementPattern` (`Straight`, `ZigZag`, `Circle`, `Chase`, `Strafe`), abstract `Enemy` (`Scout`, `Bomber`, `Sniper`, `Boss`) |
| `src/world` | `CollisionSystem`, `Spawner`, `WaveManager`, `World` (all game rules, **no SFML**) |
| `src/graphics` | `Renderer` - the only class that draws |
| `src/audio` | `AudioManager` - plays the sound events the World emits |
| `src/save` | `SaveManager`, `Settings`, `HighScoreEntry` |
| `src/game` | `Game` (main loop), abstract `GameState`; `MenuState`, `PlayState`, `PauseState`, `UpgradeState`, `GameOverState`; `MenuList` |

Tiny value types (`Vec2`, `Color`, `Stats`, enums) and class templates are header-only by necessity.

## OOP concept map
- **Constructors / destructors / RAII / smart pointers:** every owner uses `unique_ptr`; `ResourceManager` releases resources automatically; polymorphic bases have virtual destructors.
- **Encapsulation:** `Health`, `Score`, weapon cooldowns are private and changed through `takeDamage()`, `fire()`, `operator+=`.
- **Abstraction + inheritance + polymorphism:** `Entity`, `Ship`, `Enemy`, `Weapon`, `PowerUp`, `MovementPattern`, `GameState`.
  `World` keeps enemies, asteroids, wells and pickups in one `vector<unique_ptr<Entity>>`; `update()` and `renderInfo()` are virtual.
- **Composition:** a `Ship` owns its `Health`, `Inventory` and `Weapon`s; an `Enemy` owns its `MovementPattern` (strategy).
- **Copy semantics:** `Vec2`, `Stats` copy freely; `Ship`/`PlayerShip` copying is deleted (they own weapons); `Enemy::clone()` is the prototype copy used by `Spawner`.
- **Overloading:** `Entity::move(float,float)` / `move(Vec2)`, `Ship::takeDamage(int)` / `takeDamage(const Projectile&)`; **operators:** `Vec2 + - * ==`, `Score +=`, `Enemy <` (threat).
- **Static members:** `Entity::activeCount()`, `Enemy::totalDestroyed`, `Config::` constants.
- **Const correctness / this:** const getters, const-ref parameters, chained setters (`setPosition(...).setVelocity(...)`, `scaleHealth(...).setTarget(...)`).
- **Association / aggregation:** missiles and snipers reference their target (never own it); `WaveManager` references the `Spawner` and entity list.
- **Templates:** `ObjectPool<T>` (projectiles are recycled), `ResourceManager<T>`.
- **Exceptions:** `ResourceLoadException` (no usable font), `SaveFileException` (corrupt save - the game resets and shows a notice).
- **Friend / multiple inheritance:** `friend operator<<` on `Entity`; `Entity` implements the `ICollidable` interface used by `CollisionSystem`.
- **Design patterns:** State (`GameState`), Strategy (`MovementPattern`), Prototype (`Enemy::clone`), Object Pool.
- **File handling:** high scores and settings.

## Tests (no SFML needed)
```
g++ -std=c++17 tests/test_logic.cpp src/core/*.cpp src/entities/*.cpp src/weapons/*.cpp src/ships/*.cpp src/enemies/*.cpp src/world/*.cpp -o logic_tests && ./logic_tests
g++ -std=c++17 tests/test_save.cpp src/save/SaveManager.cpp -o save_tests && ./save_tests
```
`test_logic` runs bots through the full campaign with each ship, Endless mode and a mortal bot, and checks that gameplay emits sound events.

## Not included (optional stretch goals)
Local co-op, an achievements file, extra ship classes/bosses.

## Credits and asset licences
- All sprites are generated by `tools/generate_sprites.py`; all sound effects and music are synthesised by
  `tools/generate_sounds.py` (original, no third-party assets). Run them again to tweak colours or sounds.
- Font: your own `assets/fonts/main.ttf`, or a system font as a fallback (Segoe UI / Arial on Windows).
- Library: SFML 2.6 (zlib/png licence), sfml-dev.org.
