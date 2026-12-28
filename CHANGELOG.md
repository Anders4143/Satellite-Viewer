# Changelog

All changes made to get Satellite-Viewer building and running on both **Windows** and **macOS**.
The full list of planned work is in [`notes/cross_platform_port.md`](notes/cross_platform_port.md).

Each entry gives the change, the files it touched, and why it was needed.

---

## [Unreleased] — Windows / macOS port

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
- The **`Makefile`** is kept so the existing macOS build keeps working until the CMake build has been checked on a Mac. Remove it once that's done.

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

#### Known issues (still to fix)
- The app only finds `resources/`, `.env` and `save_files/` when it is run from the repo root (§3.5).
