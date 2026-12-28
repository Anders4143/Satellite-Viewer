# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

A real-time satellite viewer written in C++17 and OpenGL 3.3 core. It uses GLFW, glad, glm, Dear ImGui and libsgp4. It fetches OMM orbital elements from Space-Track.org by NORAD ID (6-digit and longer catalog numbers work), propagates orbits with SGP4, and renders satellites, orbit lines, Earth, the Sun and ground observers (with look angles to visible satellites). Scenes can be saved to and loaded from JSON. It was originally built on macOS and is being ported so it builds on both **Windows and macOS**.

## Log every change

**Every change to the project must be recorded in `CHANGELOG.md`** under the dated `[Unreleased]` section. Until 2026-12-28 this applied only to Windows/macOS port changes; since then it applies to all changes. Give the change, the files touched and the reason. When an item in its "Known issues" list is fixed, remove it from that list. `notes/cross_platform_port.md` is the full plan; its "Suggested order of work" is the roadmap.

## Build and run

The build uses CMake (`CMakeLists.txt`, `CMakePresets.json`, `vcpkg.json`). The old `Makefile` (macOS/Homebrew only) is kept until the CMake build has been checked on a Mac.

```sh
git submodule update --init --recursive          # Dear ImGui is a submodule at dependencies/include/imgui

# Windows (VCPKG_ROOT set). cmake/cl/ninja are only on PATH in a VS developer shell:
# use "Developer PowerShell for VS", run `devshell` (user's profile function), or
# & "<VS>\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
cmake --preset windows && cmake --build --preset windows
cmake --build --preset windows --target run       # runs from the repo root

# macOS
cmake --preset mac      && cmake --build --preset mac        # vcpkg
cmake --preset mac-brew && cmake --build --preset mac-brew   # Homebrew: glfw curlpp pkg-config
```

- Build output goes to `build/<preset>/`.
- There is no test suite and no linter. `omm_check` (`tools/omm_check.cpp`, built only on request with `--target omm_check`) checks the OMM path against the TLE path on Vallado's SGP4 verification cases; run it after touching `omm.cpp` or the libsgp4 patch.
- **The app must run with the repo root as its working directory.** Shaders, textures, `.env`, `cookies.txt` and `save_files/scene_saves.json` are all opened by paths relative to the current folder.
- Where dependencies come from:
  - GLFW, libcurl and curlpp: vcpkg or Homebrew.
  - libsgp4: downloaded by `FetchContent`, pinned to commit `147b1ae`, then patched with `cmake/patches/libsgp4-omm-elements.patch` (applied once by `cmake/apply_patch.cmake`). The patch adds `OrbitalElements` and `SGP4` constructors that take plain values, so satellites can be built from OMM. Don't bump libsgp4 casually: upstream v3 changed the API, and the patch would need redoing.
  - glad, glm, Eigen, nlohmann/json and stb_image: vendored in `dependencies/include`.
- `LearnGLModel` and `LearnGLMesh` are deliberately left out of the build. They're unused and would pull in Assimp.
- Space-Track login needs a `.env` file in the repo root containing `SPACETRACK_USERNAME=` and `SPACETRACK_PASSWORD=` (see `.env.example`; legacy `USERNAME=`/`PASSWORD=` keys still work). It's gitignored. `load_dotenv` returns a map instead of setting environment variables. Never read bare `USERNAME` from the environment: Windows always sets it to the Windows login name.

## Layout

The project's own code is not all in `src/`:
- `src/main.cpp`: window, GL and ImGui setup, the global camera (`Orbit_Camera`), input handling and the render loop.
- `dependencies/include/{my_libraries,camera,shader}/` + `dependencies/library_src/{my_libraries,camera,shader}/`: the headers and `.cpp` files for all the app's own classes. Everything else under `dependencies/` is third-party.
- `resources/shaders/*.vs|*.fs`: one GLSL `#version 330 core` pair per drawable type (point, line, arrow, earth, sun).

## Architecture

- **`Scene`** (`scene.h/.cpp`) is the central object. `main` creates one and calls `Scene::render_scene(camera, io, dt)` every frame. That one call:
  - drains newly fetched OMM records from the API queue and turns them into `Satellite`s;
  - builds the whole ImGui UI (`Scene::imgui`: time controls, play/pause, time multiplier, add satellite or observer, save/load);
  - draws the stars, Earth, Sun, satellites and observers, then renders ImGui.

  ImGui keyboard focus is passed back to `main` through `get_imgui_focus_status()` so that typing doesn't move the camera.
- **Simulation time** is a libsgp4 `DateTime` (`sceneTime` / `drawTime`). Everything is drawn at `drawTime`; real elapsed time doesn't drive the positions.
- **Networking is asynchronous through thread-safe queues.** `ApiHandler::norad_omm_request` starts a detached `std::thread`. That thread does a curlpp GET against Space-Track (`class/gp`, JSON), reads the reply into an `OmmRecord` and pushes it into `TSqueue` (`TSqueue.h`), or a failure into the error queue. The render thread polls with `get_omm_data_queue()` / `get_error_queue()`. The constructor logs in (`cookie_setup`), reusing the session cookie in `cookies.txt` if it hasn't expired. Both `Scene` and **each `Satellite`** own an `ApiHandler`; a satellite uses its own to refresh its elements.
- **`points.h/.cpp`** holds most of the domain model, not just point rendering:
  - `Points`: an instanced billboard quad renderer.
  - `Satellite`: `OmmRecord`, `OrbitalElements`, SGP4 propagator, point and orbit `Line`, ECI→ECEF/GMST helpers.
  - `onEarthPoint` → `SatObserver`: wraps a libsgp4 `Observer` and computes the topocentric look angles to satellites.
  - The `*Data` structs plus their `to_json`/`from_json` functions, used for scene save files (except `satelliteData`, below).
- **`omm.h/.cpp`** (no OpenGL): `OmmRecord`, a satellite's mean elements in OMM form. It covers reading and writing Space-Track/CelesTrak OMM JSON (numbers may arrive as strings), epoch parsing, conversion to libsgp4 `OrbitalElements`, and conversion from a `Tle` for old saves. It also holds `satelliteData`, whose saves store `{"satName", "omm"}` but still read the old `{"tleLine1", "tleLine2"}` form. Catalog numbers are `int64_t`, so 6-digit and longer IDs work.
- **Coordinates:** SGP4 gives ECI positions in km. `eci2opengl` maps (x, y, z) to (x, z, −y) and divides by the Earth's radius, so **1 OpenGL unit = 1 Earth radius** with +Y as the Earth's axis. `Earth` / `Sun` (`Earth.h`, `earth.cpp`) are textured spheres; the Earth is rotated by sidereal time, the Sun is placed by `SolarPosition`, and the Earth shader blends day, night and cloud textures.
- **Rendering pattern:** each drawable class owns a `Shader` (it loads `.vs`/`.fs` from `resources/shaders` in its constructor), its VAO/VBOs, and a `Draw(Camera&)` that sets the view/projection uniforms itself. That means GL objects can't be created before `gladLoadGLLoader` has run in `main`.
