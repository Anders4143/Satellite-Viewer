# Changelog

Changes to Satellite-Viewer. Until 2026-12-28 this covered only the work to get it building and running on both **Windows** and **macOS** (planned in [`notes/cross_platform_port.md`](notes/cross_platform_port.md)). From 2026-12-28 every change is logged here.

Each entry gives the change, the files it touched, and why it was needed.

---

## [Unreleased] — Windows / macOS port, OMM support

### 2026-12-08 — CMake build system

#### Added
- **`CMakeLists.txt`**: a cross-platform build that replaces the macOS-only `Makefile`.
  - Builds the app as `SatelliteViewer` (`SatelliteViewer.exe` on Windows).
  - Gets **GLFW**, **libcurl** and **curlpp** through `find_package`, so the same file works with vcpkg on Windows or macOS, or with Homebrew on macOS. curlpp falls back to `pkg-config`, because Homebrew ships no CMake config for it.
  - Downloads **libsgp4** from source (github.com/dnwrnr/sgp4) with `FetchContent` and builds it as a static library. It is pinned to commit `147b1ae` (2024-12-03), the last upstream version whose headers match the ones the project used. Upstream has since moved to an incompatible v3.
  - Builds **glad** and **Dear ImGui** (GLFW and OpenGL3 backends) as their own static libraries.
  - Defines `_USE_MATH_DEFINES`, because MSVC only provides `M_PI` with it. `M_PI` is used in `circle.cpp`, `points.cpp`, `scene.cpp`, `sphere.cpp` and `triangle.cpp`.
  - Defines `GL_SILENCE_DEPRECATION` on macOS to hide Apple's OpenGL deprecation warnings.
  - Uses MSVC warning flags (`/W3 /utf-8 /permissive-`) on Windows and `-Wall -Wextra` elsewhere.
  - Sets the Visual Studio debugger working directory to the repo root, and adds a `run` target that starts the app from the repo root. The app still opens `resources/`, `.env`, `cookies.txt` and `save_files/` relative to the current folder.
  - Stops the build early with a clear message if the `imgui` git submodule hasn't been checked out.
- **`CMakePresets.json`**: one-command build setups:
  - `windows`: MSVC + Ninja + vcpkg (`x64-windows`)
  - `mac`: Ninja + vcpkg
  - `mac-brew`: Ninja + Homebrew libraries (`/opt/homebrew`, `/usr/local`)
  - Build output goes to `build/<preset>/`.
- **`vcpkg.json`**: vcpkg manifest listing `glfw3`, `curl` and `curlpp`, pinned to vcpkg baseline `94925a40`.
- **README**: a "Building" section with Windows and macOS steps.
- **`notes/cross_platform_port.md`**: the review of everything that needs to change for Windows and macOS support.
- **`CHANGELOG.md`**: this file.

#### Removed
- **`dependencies/library/libglfw.3.4.dylib`**: a macOS-only binary that can't be used on Windows. GLFW now comes from vcpkg or Homebrew.
- **`dependencies/include/GLFW/`**: vendored GLFW headers. They would have shadowed the headers of whichever GLFW version is installed, risking a mismatch.
- **`dependencies/include/libsgp4/`**: vendored libsgp4 headers. These now come from the source CMake downloads, so headers and library always match.
- **Assimp dependency**: `LearnGLModel.cpp` and `LearnGLMesh.cpp` are no longer compiled. They were never used by the app and were the only reason Assimp was required. The files themselves are still in the repo.

#### Changed
- **`.gitignore`**: added `out/`, `.vs/`, `CMakeUserPresets.json`, `*.exe`, `*.pdb` and `*.ilk` (Windows and IDE build output).

#### Not yet changed
- The **`Makefile`** is kept so the existing macOS build keeps working until the CMake build has been checked on a Mac. Remove it once that's done. *(Removed 2026-12-28; see below.)*

### 2026-12-08 — Windows toolchain installed, first Windows build

#### Development environment (this Windows PC, not part of the repo)
- Installed **Visual Studio Build Tools 2026** (v18, "Desktop development with C++" workload) with `winget`. It provides MSVC 19.52, CMake and Ninja, under `C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools`.
- Installed **vcpkg** in `C:\vcpkg` and set the user environment variable `VCPKG_ROOT=C:\vcpkg`.

#### Changed
- **`CMakeLists.txt`**: defines `NOMINMAX` on Windows. curl pulls in `<windows.h>`, whose `min`/`max` macros broke `std::min` in libsgp4's `DateTime.h` (error C2589).

#### Verified
- `cmake --preset windows` configures successfully, and vcpkg builds glfw3, curl, curlpp and zlib.
- With `NOMINMAX` added, every source file compiles with MSVC except the two listed under Known issues.

### 2026-12-08 — First successful Windows build

#### Fixed
- **`ApiHandler.cpp` (`load_dotenv`)**: `setenv` doesn't exist on Windows. It now calls `_putenv_s` under `#ifdef _WIN32` and keeps `setenv` on macOS/Linux.
- **`mesh.cpp` (`Mesh::GenerateVAO`)**: replaced the variable-length arrays `float vertices[8*rows]` and `int indices[3*n_F]` with `std::vector<float>` / `std::vector<int>`. MSVC rejects VLAs (errors C3615 / C2131); they were only a Clang/GCC extension, and a large mesh could overflow the stack. The `glBufferData` sizes now come from `vector.size() * sizeof(T)`, because `sizeof` on a vector doesn't give the data size.

#### Verified
- `cmake --build --preset windows` compiles and links `build/windows/SatelliteViewer.exe` with MSVC 19.52, with no errors (some double→float conversion warnings remain). vcpkg copies `glfw3.dll`, `libcurl-d.dll`, `curlpp.dll` and `libzd.dll` next to the exe automatically.

#### Known issues at the time
- The app crashed at startup without a `.env` file. Fixed in the next entry.

### 2026-12-08 — Space-Track credential loading (`.env`)

#### Fixed
- **Startup crash with no `.env`** (`ApiHandler.cpp`, `cookie_setup`). Building `std::string` from `std::getenv(...)` crashed when the variable wasn't set (`nullptr`), on both macOS and Windows. Missing credentials now print a clear message and skip the login. The app keeps running; satellite lookups just fail until a `.env` is added.
- **Windows `USERNAME` clash.** Windows always sets the environment variable `USERNAME` to the Windows login name, so a missing or misnamed `.env` meant the app silently tried to log in to Space-Track as that user. Credentials are now read as follows:
  1. `SPACETRACK_USERNAME` / `SPACETRACK_PASSWORD` from `.env` (new preferred names);
  2. `USERNAME` / `PASSWORD` from `.env`, so the original macOS `.env` still works unchanged;
  3. `SPACETRACK_USERNAME` / `SPACETRACK_PASSWORD` as real environment variables.

  The bare `USERNAME`/`PASSWORD` names are never read from the process environment.
- **CRLF `.env` files.** The parser only trimmed the start of each value, so a `.env` saved with Windows line endings sent a password ending in `\r`. Keys and values are now trimmed at both ends. Optional surrounding quotes (`KEY="value"`) are also accepted.

#### Changed
- **`ApiHandler::load_dotenv`** (`ApiHandler.h`/`.cpp`) now returns a `std::map<std::string, std::string>` instead of writing into the process environment. This removes the need for `setenv`/`_putenv_s` entirely, including the `#ifdef _WIN32` added in the previous entry. Added `ApiHandler::get_credential` for the lookup order above.

#### Added
- **`.env.example`**: a template showing the expected keys.

#### Verified
- Builds with MSVC. Ran `SatelliteViewer.exe` from the repo root on Windows for 15 s with no `.env`. It printed the missing-credentials message to stderr and kept running. No shader-compile or texture-load errors were printed, so every file in `resources/` loaded.

### 2026-12-08 — Windows end-to-end check

#### Verified
- With the original macOS `.env` (legacy `USERNAME`/`PASSWORD` keys, password containing `_` and `!`), the app logged in to Space-Track on Windows. The response was `""` and the `chocolatechip` session cookie was saved to `cookies.txt`.
- The user confirmed that the scene renders correctly and that adding a satellite by NORAD ID works on Windows.

### 2026-12-08 — Setup instructions

#### Changed
- **README**: replaced the short "Building" section with a full "Setup" guide for Windows and macOS. It covers cloning with submodules, installing the tools (Build Tools + vcpkg via `winget` on Windows; Xcode CLT + Homebrew or vcpkg on macOS), creating `.env` from `.env.example`, the build command for each preset, running from the repo root, the in-app controls, and troubleshooting.
- **README reorganized**: it now starts with the app description and screenshot, then Features, Setup, Using the app and Troubleshooting. The original project goals and learning resources moved to an "About this project" section at the end. It also notes that the app runs on Windows and macOS.

### 2026-12-08 — `save_files/` folder kept in the repo

#### Fixed
- **Saving scenes on a fresh clone** (Windows and macOS). `save_files/` was fully gitignored, so it never existed after cloning, and `Scene::save_scene` failed silently when it couldn't open `save_files/scene_saves.json`.

#### Added
- **`save_files/.gitkeep`**: an empty placeholder so git keeps the folder.

#### Changed
- **`.gitignore`**: `save_files/*` still ignores everything in the folder, and `!save_files/.gitkeep` keeps the placeholder. Personal scene saves (`scene_saves.json`) stay out of git.
- **README**: removed the manual `mkdir save_files` step.

### 2026-12-08 — Saving scenes reports errors and recreates `save_files/`

#### Fixed
- **`Scene::save_scene`** (`scene.cpp`): creates `save_files/` with `std::filesystem::create_directories` if it's missing, and checks that `scene_saves.json` actually opened and was written. Before, `ofstream` failed silently and the user believed the scene was saved.
- **Scene no longer lost on a failed save.** `clear_scene()` used to run whether or not the write succeeded; it now only runs after a successful save.
- **Accurate error message in the UI.** The "Save Scene Error" popup always said "Scene already saved with this name" whenever `save_scene` returned false. It now shows the real reason: a duplicate name, the folder couldn't be created, or the file couldn't be opened or written.

#### Changed
- **`Scene::save_scene(string name)` → `save_scene(string name, string& error)`** (`scene.h`/`scene.cpp`). The new `error` output carries the failure message to the save popup in `Scene::imgui`. Added `#include <filesystem>` to `scene.h`.

#### Verified
- Builds with MSVC on Windows. Saving through the UI still needs a manual check.

### 2026-12-28 — First successful macOS CMake build

#### Fixed
- **`CMakeLists.txt`**: `cmake --preset mac-brew` failed with `Imported target "PkgConfig::CURLPP" includes non-existent path "include"`. Homebrew's `curlpp.pc` contains relative paths (`-Iinclude -Llib`), which CMake rejects. When there is no curlpp CMake config, the header and library are now located with `find_path` / `find_library` instead of `pkg-config`. Windows is unaffected, because vcpkg provides a CMake config.

#### Verified
- `mac-brew` configures, compiles and links on an Intel Mac with AppleClang 17. The app ran from the repo root for 12 s, logged in to Space-Track and printed no shader or texture errors. The user confirmed that the scene renders correctly and that adding a satellite and saving/loading scenes work on macOS. The `mac` (vcpkg) preset is untested.

### 2026-12-28 — Windows rebuild after the macOS fix; building outside the developer shell

#### Verified
- The `windows` preset still configures, builds and runs on Windows with the macOS curlpp change (commit `623f815`). The app ran from the repo root and logged in to Space-Track.

#### Changed
- **`README.md`**: the Windows build steps now explain that `cmake`, `cl` and Ninja are only on the PATH in a Visual Studio developer shell, which is why a normal terminal reports `cmake` as not recognized. They give three ways to get one: the Start-menu shortcut, running `Launch-VsDevShell.ps1` in the terminal you already have open, or a `devshell` function in the PowerShell profile (plus the `RemoteSigned` execution policy that the profile needs to load). Added a matching Troubleshooting entry, and a note that running the `.exe` works from any terminal.
- **`CLAUDE.md`**: the Windows build note mentions `devshell` / `Launch-VsDevShell.ps1`.

#### Development environment (this Windows PC, not part of the repo)
- Added a `devshell` function to the user's PowerShell profile (`Documents\WindowsPowerShell\Microsoft.PowerShell_profile.ps1`). It finds the Build Tools with `vswhere` and loads the x64 developer environment without changing folder.
- Set the CurrentUser execution policy to `RemoteSigned` so that the profile loads.

### 2026-12-28 — Loading scenes handles a missing or empty save file

#### Fixed
- **`scene.cpp`, `scene.h`**: clicking "Load Scene" when no scene had been saved (`save_files/scene_saves.json` missing) crashed the app, because the null JSON was converted to `vector<sceneData>` and threw an uncaught exception. The new `Scene::read_saved_scenes` reads the file once, when "Load Scene" is clicked. It shows a "Load Scene Error" popup instead of opening the Load window when:
  - the file is missing, empty or holds no scenes ("No saved scenes yet…");
  - the file can't be opened or isn't valid JSON (damaged);
  - none of its entries can be read. If only some can't, those are skipped and logged to stderr.
- A scene that fails while loading (for example a hand-edited save with a bad TLE) now shows an error and leaves an empty scene, instead of crashing.

#### Changed
- The Load window no longer re-reads and re-parses the save file every frame while it's open.
- `save_scene_error` became `scene_error_popup(popupId, error)`, so the save and load errors share one popup. It uses `TextUnformatted`, because messages contain file paths and exception text that `ImGui::Text` would read as format strings.

#### Verified
- Builds with MSVC on Windows. Windows Application Control blocked the newly built `.exe` from starting, so the UI paths haven't been clicked through yet.

### 2026-12-28 — Satellites use OMM data instead of TLEs

Catalog numbers ran past 99999, so new satellites get 6-digit numbers, and the fixed-width TLE format can't hold them. OMM (CCSDS Orbit Mean-Elements Message) carries the same SGP4 mean elements, in named fields with no width limit. The SGP4 math hasn't changed; only how the elements are read in.

#### Added
- **`cmake/patches/libsgp4-omm-elements.patch`**: a patch to the pinned libsgp4 (`147b1ae`). Before it, libsgp4 could only build a satellite from two TLE text lines. The patch adds:
  - an `OrbitalElements` constructor that takes plain values (angles in radians, mean motion in rev/day, B*, epoch);
  - `SGP4(const OrbitalElements&)` and `SGP4::SetElements`.

  The existing TLE constructor now passes its values to the new one, so both paths run exactly the same code.
- **`cmake/apply_patch.cmake`**: applies a patch once. It skips a patch that is already applied, because CMake can rerun the patch step on an existing checkout.
- **`.gitattributes`**: `*.patch -text`, so patch files keep LF line endings on every OS. Tested: the patch applies to both CRLF (Windows `core.autocrlf=true`) and LF checkouts.
- **`dependencies/include/my_libraries/omm.h`, `dependencies/library_src/my_libraries/omm.cpp`** (no OpenGL):
  - `OmmRecord` stores a satellite's elements in OMM form, with the catalog number as `int64_t`.
  - JSON reading and writing use the OMM keyword names. Reading accepts numbers as JSON numbers (CelesTrak) or as strings (Space-Track), and rejects missing or malformed fields with a message naming the field.
  - `parse_omm_epoch` / `format_omm_epoch` handle the epoch to the microsecond, rounding on the 7th fractional digit. Rounding carries correctly over a second, day or year boundary.
  - `to_orbital_elements` converts a record to libsgp4's elements; `omm_from_tle` converts a TLE to a record.
  - `satelliteData` (the scene-save form of a satellite) moved here from `points.h`.
- **`tools/omm_check.cpp`** and the `omm_check` CMake target (built only on request, needs no network or OpenGL). It propagates each of Vallado's SGP4 verification cases (`SGP4-VER.TLE`, shipped with libsgp4) over its own time range in two ways:
  - straight from the TLE;
  - TLE → OMM → JSON with every number as a string, the way Space-Track sends it → OMM → SGP4.

  The two results must be identical. It also checks:
  - 6- and 9-digit catalog numbers;
  - reading old TLE saves;
  - epoch parsing edge cases;
  - that bad records are rejected.

#### Changed
- **`ApiHandler.h/.cpp`**:
  - The Space-Track `gp` query (now with an explicit `/format/json/`) is read into an `OmmRecord` from its OMM fields, not from `TLE_LINE0/1/2`.
  - The queue holds `OmmRecord`s.
  - An empty reply is now an error rather than a crash risk, and failures are logged to stderr with the reason.
  - Renamed: `norad_tle_request` → `norad_omm_request`, `get_tle_data_queue` → `get_omm_data_queue`, `get_tle_from_request` → `get_omm_from_request`.
- **`points.h/.cpp`**:
  - `Satellite` holds an `OmmRecord` (`sat_omm`) instead of a `Tle` (`sat_tle`), and builds `OrbitalElements` and `SGP4` from it. The members were reordered so that each is built after what it depends on.
  - New `get_name()`.
  - `update_tle` → `update_omm`, which builds the new elements before replacing the old ones, so a bad refresh leaves the satellite unchanged (logged to stderr). `update_tle_request` → `request_omm_update`.
- **Scene saves**:
  - Satellites are saved as `{"satName", "omm": {...}}`.
  - Saves written before this change (`{"satName", "tleLine1", "tleLine2"}`) still load, converted through `omm_from_tle`.
  - Names from old saves drop Space-Track's `"0 "` TLE line-0 prefix, matching the `OBJECT_NAME` that new downloads use.
  - Older builds of the app can't read the new save format.
- **`scene.h/.cpp`**:
  - `add_satellite` takes an `OmmRecord`.
  - `update_tles` → `update_orbital_data`, and the button "Update TLE's" is now "Update Orbital Data".
  - Each satellite's "Tle" section is now "Orbital elements (OMM)", listing NORAD ID, epoch, inclination, RAAN, eccentricity, argument of perigee, mean anomaly, mean motion and B*.
- **`CMakeLists.txt`**: applies the libsgp4 patch through `FetchContent` `PATCH_COMMAND` (and finds Git for it), adds `omm.cpp` to the app, and adds the `omm_check` target.
- **`README.md`, `CLAUDE.md`**: describe OMM, the patch and `omm_check`.
- **`CLAUDE.md`, this file**: every change is now logged here, not only port changes.

#### Verified
- Windows (MSVC): configure applied the patch to the existing, unpatched libsgp4 checkout. The app and `omm_check` build without new warnings.
- `omm_check` passes. 33 verification cases, 659 positions: the TLE and OMM paths agree **exactly** (0 km, 0 km/s difference), including the cases where SGP4 throws partway through (decay). A deliberately planted unit bug (inclination in radians instead of degrees) made it fail, so the comparison does detect errors.
- The app starts and logs in to Space-Track. The user confirmed on Windows that, with live Space-Track data, adding the ISS (25544), viewing its "Orbital elements (OMM)" section, "Update Orbital Data", and saving and loading a scene all work.
- **Not yet checked:** loading a pre-OMM save, and the macOS build (development continues on Windows for now).

### 2026-12-28 — Makefile removed

#### Removed
- **`Makefile`**: it was kept only until the CMake build had been checked on a Mac. That happened on 2026-12-28 (`mac-brew`, above). It could no longer build the project anyway:
  - it linked an installed libsgp4 (`-lsgp4s`) without the OMM patch;
  - it didn't compile `omm.cpp`;
  - it still required Assimp for the unused `LearnGLModel`/`LearnGLMesh`;
  - it only worked on macOS with Homebrew.
- **`.gitignore`**: the `main` entry, which ignored the Makefile's output program. CMake builds into `build/`, which is still ignored.

#### Changed
- **`CLAUDE.md`**: the build section no longer says the Makefile is being kept.
- **`notes/cross_platform_port.md`**: section 1 (build system) is marked done.

### 2026-12-28 — Unused files removed

#### Removed
- **`.DS_Store`** (6 files: the repo root, `dependencies/`, `dependencies/include/`, `dependencies/include/Eigen/`, `dependencies/include/Eigen/src/`, `dependencies/library_src/`). These are macOS Finder metadata, not project files. This finishes the housekeeping step in `notes/cross_platform_port.md`.
- **`dependencies/include/my_libraries/LearnGLModel.h`, `LearnGLMesh.h`, `dependencies/library_src/my_libraries/LearnGLModel.cpp`, `LearnGLMesh.cpp`**: unused, and the only code that needed Assimp. The CMake build already skipped them. This finishes step 2 of the port plan.
- **`dependencies/include/my_libraries/ring.h`**: an unfinished 7-line file (`class Ring : public Model` with no body) with no `.cpp`, included nowhere.
- **`resources/textures/awesomeface.png`, `container.jpg`, `earthmap1k.jpg`** (about 580 KB): loaded nowhere. The first two are LearnOpenGL tutorial textures; the Earth now uses `EarthTexture.png`.

#### Changed
- **`.gitignore`**: added `.DS_Store`, so a Mac doesn't commit new ones.
- **`CMakeLists.txt`**: removed the comment about leaving out LearnGLModel/LearnGLMesh.
- **`CLAUDE.md`**: removed the note about LearnGLModel/LearnGLMesh.
- **`notes/cross_platform_port.md`**: section 4 (housekeeping) is marked done.

#### Kept on purpose
- `arrow`, `circle` and `triangle` (and `resources/shaders/arrow.vs/.fs`) are compiled but never used. They were left in place for now.

#### Known issues (still to fix)
- The app only finds `resources/`, `.env` and `save_files/` when it is run from the repo root (§3.5).
