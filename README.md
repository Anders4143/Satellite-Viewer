# Satellite Viewer
A 3D satellite viewer built with C++ and OpenGL. It shows satellites orbiting the Earth in real time and predicts their future positions from orbital element data (OMM) using the SGP4 propagation model.

<img width="1792" height="1120" alt="Satellite Viewer screenshot" src="https://github.com/user-attachments/assets/3dd7752a-dafd-4c8e-8da4-bbe2923d23d0" />

## Features
- Display satellites orbiting the Earth in real time, and predict their future orbital positions using OMM orbital element data with the SGP4 propagation model. Six-digit (and longer) NORAD catalog numbers are supported.
- Add multiple satellites by NORAD ID.
- Add multiple observers by longitude and latitude. Each observer displays viewing angles to the visible satellites in the scene.
- Save and load different scenes of satellites and observers.
- Runs on **Windows** and **macOS**.

## Setup
The app builds with CMake. External libraries (GLFW, libcurl and curlpp) come from [vcpkg](https://vcpkg.io), or from Homebrew on macOS. libsgp4 is downloaded, patched (see `cmake/patches/`) and built automatically. Everything else is included in `dependencies/`.

### 1. Get the code
Dear ImGui is a git submodule, so clone with `--recursive`:
```sh
git clone --recursive https://github.com/Anders4143/Satellite-Viewer.git
cd Satellite-Viewer
```
If you already cloned without it, run `git submodule update --init --recursive`.

### 2. Install the tools (one time)

**Windows**
1. Install [Visual Studio Build Tools](https://visualstudio.microsoft.com/downloads/) (or Visual Studio Community) with the **"Desktop development with C++"** workload. This includes the MSVC compiler, CMake and Ninja.
   ```powershell
   winget install Microsoft.VisualStudio.BuildTools --override "--quiet --wait --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
   ```
2. Install vcpkg and set `VCPKG_ROOT`:
   ```powershell
   git clone https://github.com/microsoft/vcpkg C:\vcpkg
   C:\vcpkg\bootstrap-vcpkg.bat
   [Environment]::SetEnvironmentVariable('VCPKG_ROOT', 'C:\vcpkg', 'User')   # then open a new terminal
   ```

**macOS** (Homebrew)
```sh
xcode-select --install                          # Apple compiler, if not already installed
brew install cmake ninja glfw curlpp pkg-config
```
To use vcpkg instead of Homebrew libraries, install vcpkg the same way as on Windows (`./bootstrap-vcpkg.sh`), set `VCPKG_ROOT`, and use the `mac` preset below.

### 3. Add your Space-Track login
Satellite data (OMM orbital elements) is downloaded from [Space-Track.org](https://www.space-track.org), which needs a free account. Copy `.env.example` to `.env` in the repository root and fill in your login:
```
SPACETRACK_USERNAME=your-email@example.com
SPACETRACK_PASSWORD=your-password
```
`.env` is gitignored, so your credentials are never committed. Older `.env` files that use `USERNAME=` / `PASSWORD=` still work. Without a `.env`, the app still starts, but adding satellites will fail.

### 4. Build
| Platform | Command |
|---|---|
| Windows | `cmake --preset windows` then `cmake --build --preset windows` |
| macOS (Homebrew) | `cmake --preset mac-brew` then `cmake --build --preset mac-brew` |
| macOS (vcpkg) | `cmake --preset mac` then `cmake --build --preset mac` |

On Windows, `cmake`, the MSVC compiler and Ninja come with the Build Tools and are only on the PATH in a **Visual Studio developer shell**. In a normal terminal you'll get `cmake : The term 'cmake' is not recognized`. Use one of these:
- Open **Developer PowerShell for VS** from the Start menu, then `cd` to the repository.
- Or load the developer environment into the terminal you already have open (you stay in the same folder):
  ```powershell
  & "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
  ```
  The `18` is the Visual Studio version; change it if yours is different. To make this a one-word `devshell` command, put it in a function in your PowerShell profile (`notepad $PROFILE`):
  ```powershell
  function devshell {
      $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
      $env:PATH = "$(Split-Path $vswhere);$env:PATH"
      $vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
      & "$vs\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
  }
  ```
  If the profile doesn't load ("running scripts is disabled on this system"), run `Set-ExecutionPolicy -Scope CurrentUser RemoteSigned` once.
- Or build from Visual Studio, or from VS Code with the CMake Tools extension.

The first build takes several minutes while vcpkg compiles the libraries; later builds are fast. Output goes to `build/<preset>/`.

### 5. Run
Run the app **from the repository root**. It loads `resources/`, `.env` and `save_files/` from the current folder. Running the `.exe` itself works from any terminal; only building needs the developer shell.
```sh
.\build\windows\SatelliteViewer.exe        # Windows
./build/mac-brew/SatelliteViewer           # macOS
```
Or build and run in one step: `cmake --build --preset <preset> --target run`.

Saved scenes are written to `save_files/scene_saves.json`. The folder is part of the repo, but your saves are gitignored. Satellites are saved as OMM elements; saves from older versions, which stored TLE lines, still load.

To check the OMM code against libsgp4's TLE code (no network needed), build and run `omm_check`:
```sh
cmake --build --preset <preset> --target omm_check
./build/<preset>/omm_check                  # .\build\windows\omm_check.exe on Windows
```

## Using the app
- **Camera:** `W`/`S` and `A`/`D` orbit around the Earth; `Space` / `Left Shift` zoom in / out.
- **Window:** `F` toggles fullscreen; `Esc` quits.
- **Satellite Manager panel:**
  - Add a satellite by its NORAD ID (e.g. `25544` for the ISS) and toggle orbit lines.
  - Add an observer by name, latitude and longitude.
  - Use play/pause, the speed multiplier and the time slider to move the simulation through time.
  - Use "Update Orbital Data" to download the newest elements for every satellite in the scene. Each satellite's "Orbital elements (OMM)" section shows the values it is using.
  - Save, load or reset scenes.

## Troubleshooting
- **"Dear ImGui submodule is missing"**: run `git submodule update --init --recursive`.
- **`cmake` is not recognized (Windows)**: you're in a normal terminal. Open Developer PowerShell for VS, or load the developer shell as described in [Build](#4-build).
- **`libsgp4-omm-elements.patch could not be applied`**: the downloaded libsgp4 source was changed by hand. Delete `build/<preset>/_deps/sgp4-*` and configure again.
- **CMake can't find vcpkg / `VCPKG_ROOT`**: set the environment variable and open a new terminal.
- **`Could not open .env` / credentials not found**: make sure `.env` is in the repository root and the app is started from there.
- **Black screen or missing Earth texture**: the app wasn't started from the repository root.
- **Login fails with correct credentials**: delete `cookies.txt` (a stale session) and try again.

## About this project
This project started as my first steps into learning OpenGL.

### Project goals
- Learn OpenGL with the GLFW, glad and glm libraries.
- Enhance C/C++ skills.
- Enhance object-oriented programming skills.

### Learning resources
- Following the guide by Joey de Vries (https://learnopengl.com/About).
