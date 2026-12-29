# Making Satellite-Viewer build and run on Windows and macOS

Findings from a review of the repo (Dec 2026). Sections marked "Status" have been done; `CHANGELOG.md` records every change.

## 1. Build system (main blocker)

> **Status (2026-12-28): done.** CMake builds on Windows and was checked on macOS (`mac-brew`), and the `Makefile` has been removed. The notes below are the original analysis.

The `Makefile` only works on macOS:

| Line(s) | Problem on Windows |
|---|---|
| `CXX := clang++`, `CC := clang` | Usually not on PATH; Windows normally uses MSVC (`cl`) or MinGW `g++`. |
| `BREW_PREFIX := $(shell brew --prefix)`, `ASSIMP_PREFIX := ...` | Homebrew doesn't exist on Windows. |
| `-Wl,-rpath,...` | rpath is a Unix linker idea; MSVC has no such flag. |
| `-framework OpenGL` | macOS only. Windows links `opengl32` (Linux: `GL`). |
| `-lsgp4s -lcurlpp -lcurl -lglfw -lassimp` | Libraries were installed via brew or by hand on the Mac; none exist on Windows. |
| `@mkdir -p`, `rm -rf`, `./$(OUT_EXE)`, `wc -l` | Unix shell commands; they fail in cmd/PowerShell. |
| `OUT_EXE := main` | Becomes `main.exe` on Windows (and `.gitignore` only ignores `main`). |

**Recommendation:** replace the Makefile with **CMake** and get the third-party libraries from **vcpkg** (or CMake `FetchContent`). The same `CMakeLists.txt` then builds with Visual Studio or VS Code on Windows and with clang or Xcode on the Mac.

- Use `find_package(OpenGL)` and link `OpenGL::GL` instead of `-framework OpenGL`.
- Use `find_package(glfw3)`, `find_package(CURL)`, and so on, instead of hardcoded `-l` flags.
- Keep `-Wall -Wextra` behind a check for GCC/Clang; MSVC uses `/W4`.
- Add a `CMakePresets.json` with a Windows preset and a macOS preset so each machine builds with one command.

## 2. Third-party dependencies

| Library | Current state | What to do |
|---|---|---|
| GLFW | Headers are vendored, but the only binary is `dependencies/library/libglfw.3.4.dylib` (macOS only). The Makefile actually links brew's copy. | Get it from vcpkg (`glfw3`) or FetchContent. Delete the `.dylib` and the vendored GLFW headers so they can't get out of sync with the library. |
| libcurl + curlpp | Installed on the Mac outside the repo. | vcpkg has both (`curl`, `curlpp`). Another option is to drop curlpp and use libcurl directly, or use `cpr`. curlpp is old and barely maintained. |
| libsgp4 (`-lsgp4s`) | Only the headers are in the repo. The library was built and installed by hand on the Mac. | Add the source (github.com/dnwrnr/sgp4) as a git submodule or via FetchContent and build it as part of the project. It already builds with CMake on Windows. |
| Assimp | The Makefile requires it, but **nothing uses it**. `LearnGLModel.cpp/.h` and `LearnGLMesh` are compiled only because of the `$(wildcard ...)` and are never used in `main.cpp`. | Simplest fix: stop compiling `LearnGLModel`/`LearnGLMesh` (or delete them) and remove Assimp entirely. Otherwise add `assimp` through vcpkg. |
| glad, glm, Eigen, nlohmann/json, stb_image, imgui | Vendored, header-only or built from source. | Nothing to do; these are already cross-platform. Make sure people clone with `git clone --recursive` (or run `git submodule update --init`) for imgui. |

## 3. Source code changes

### 3.1 `setenv` doesn't exist on Windows
`dependencies/library_src/my_libraries/ApiHandler.cpp:197`

```cpp
setenv(key.c_str(), value.c_str(), 1);  // POSIX: Linux/macOS
```
This line won't compile with MSVC. Use `_putenv_s(key.c_str(), value.c_str())` under `#ifdef _WIN32`. A better fix is to stop going through environment variables: have `load_dotenv` return a `std::map<std::string, std::string>` and read the credentials from that map.

### 3.2 `USERNAME` clashes with a built-in Windows variable (subtle bug)
`ApiHandler.cpp:92-93`

```cpp
const std::string username = std::getenv("USERNAME");
const std::string password = std::getenv("PASSWORD");
```
Windows always sets `USERNAME` to your login name (`ander`). If `.env` fails to load (wrong working directory, wrong key name, and so on), the app silently tries to log in to Space-Track as `ander`.
- Rename the keys to something like `SPACETRACK_USER` / `SPACETRACK_PASS` (also update your `.env`).
- `std::getenv` returns `nullptr` when the variable is missing, and building a `std::string` from `nullptr` crashes. This happens on macOS too. Check for null first and print a clear error.

### 3.3 Windows line endings break the password from `.env`
`ApiHandler.cpp:190-195`. The parser trims trailing whitespace from the **key** but only *leading* whitespace from the **value**. If `.env` is saved with Windows CRLF line endings (Notepad, VS Code on Windows), each value ends in `\r`. The password sent to Space-Track is then wrong and login fails. Trim trailing whitespace from the value as well, including `\r`.

### 3.4 `M_PI` isn't standard C++
`M_PI` is used in `circle.cpp`, `points.cpp`, `scene.cpp`, `sphere.cpp` and `triangle.cpp`. MSVC only defines it if `_USE_MATH_DEFINES` is defined before `<cmath>`. MinGW with `-std=c++17` (strict mode) also hides it. Options:
- Add `_USE_MATH_DEFINES` as a compile definition in CMake (quickest fix), or
- Replace it with `glm::pi<float>()` / `glm::two_pi<float>()` (already included) or C++20's `std::numbers::pi`.

### 3.5 Relative file paths depend on the working directory
Every asset is opened by a path relative to the folder the program is started from:
- shaders: `"resources/shaders/*.vs/.fs"` (arrow.cpp, earth.cpp, line.cpp, points.cpp)
- textures: `"resources/textures/..."` (earth.cpp)
- `".env"`, `"cookies.txt"` (ApiHandler.cpp, main.cpp)
- `"save_files/scene_saves.json"` (scene.cpp)

On the Mac you ran `./main` from the repo root, so this worked. On Windows, Visual Studio or CMake puts the exe in something like `build/Debug/` and runs it from there, so every shader and texture load fails. Fixes, from quickest to most robust:
1. Set the debugger working directory to the repo root (`VS_DEBUGGER_WORKING_DIRECTORY` in CMake, or `cwd` in `.vscode/launch.json`).
2. Have CMake copy `resources/` next to the exe after each build.
3. At startup, find the folder the exe is in and build every path from it with `std::filesystem::path` (`GetModuleFileNameW` on Windows, `_NSGetExecutablePath` on macOS). You could also pass a `RESOURCE_DIR` define from CMake.

### 3.6 The `save_files/` folder is never created
`save_files/*` is in `.gitignore`, so a fresh clone (on either OS) has no `save_files/` folder. `ofstream outSaveFile(fileName)` in `Scene::save_scene` (scene.cpp:144) then fails **silently** and the scene is lost. Call `std::filesystem::create_directories("save_files")` before writing, and check `outSaveFile.is_open()`.

### 3.7 Things that are already fine
- `GLFW_OPENGL_FORWARD_COMPAT` is already inside `#ifdef __APPLE__` (main.cpp:108). OpenGL 3.3 core works on Windows.
- All shaders use `#version 330 core`, which Windows drivers support.
- glad loads functions through `glfwGetProcAddress`, which works on every platform.
- Threads (`std::thread`, `std::mutex`, `condition_variable` in TSqueue) are standard C++.
- Include paths use the same letter case as the filenames that matter, and both macOS and Windows ignore case anyway. (Note for Linux: `earth.cpp` vs `Earth.h` is fine because the include says `Earth.h`.)

### 3.8 Minor or optional
- **High-DPI on Windows:** `ImGui_ImplGlfw_GetContentScaleForMonitor` returns values like 1.25 or 1.5 on Windows. The UI scaling code already handles this. `SRC_WIDTH/SRC_HEIGHT` are physical pixels on Windows but scaled points on macOS, so the starting window may look smaller on a high-DPI Windows monitor.
- **curl and HTTPS on Windows:** vcpkg's curl uses Windows' built-in TLS (Schannel) by default, so you don't need to manage a CA bundle. If you build curl with OpenSSL instead, you'll need `CURLOPT_CAINFO`.
- `std::stol` for the cookie expiry: `long` is 32-bit on Windows. That works until 2038, but `std::stoll` / `int64_t` is safer.
- `typeid(camera)` in main.cpp needs `#include <typeinfo>`. Clang let it slide through other includes; MSVC may not.

## 4. Repo housekeeping

> **Status (2026-12-28):** the `.DS_Store` files are deleted and ignored, and the unused `LearnGLModel`/`LearnGLMesh` code (with it, the Assimp dependency) is gone. Unused tutorial textures and the empty `ring.h` were removed too.

- Delete the committed `.DS_Store` files (root, `dependencies/`, `dependencies/include/`, `Eigen/`, `Eigen/src/`, `library_src/`) and add `.DS_Store` to `.gitignore`.
- Add to `.gitignore`: `main.exe`, `*.exe`, `*.pdb`, `*.ilk`, `out/`, `.vs/`, `build*/`, `CMakeUserPresets.json`.
- Add a `.gitattributes` to control line endings. Your Windows git has `core.autocrlf=true`, so shaders and `.env`-style files are checked out with CRLF. GLSL tolerates that, but pinning it avoids surprises:
  ```
  * text=auto
  *.vs text eol=lf
  *.fs text eol=lf
  *.jpg binary
  *.png binary
  ```
- Add a `.env.example` (with placeholder keys) so the required variable names are documented.
- **OneDrive:** the repo lives in `OneDrive\Documents\GitHub`. OneDrive will try to sync the `build/` folder (thousands of object files), which slows builds and sometimes locks files mid-link. Consider moving the repo out of OneDrive (for example to `C:\dev\Satellite-Viewer`) or excluding the build folder from syncing.
- Update the README with build steps for each OS (install vcpkg or brew, `cmake --preset windows` / `cmake --preset mac`, and set up `.env`).

## 5. Suggested order of work

1. Housekeeping (`.DS_Store`, `.gitignore`, `.gitattributes`, `.env.example`).
2. Remove the unused Assimp/LearnGL code.
3. Write `CMakeLists.txt` and the vcpkg manifest (`vcpkg.json`: glfw3, curl, curlpp); bring in sgp4 as a submodule.
4. Code fixes: `setenv`, the env var names and null check, `.env` value trimming, `M_PI`, `save_files` creation, `<typeinfo>`.
5. Resource path handling (working directory or exe-relative paths).
6. Build and run on Windows, then confirm the Mac still builds with the same CMake.
