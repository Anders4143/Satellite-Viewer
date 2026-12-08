# First steps into learning OpenGL
### Project goals
- Learn OpenGL with GLFW, glad and glm libraries.
- Enhance C/C++ skills.
- Enhance object oriented programing skills.

### Learning resources
- Following the guide by Joey de Vries (https://learnopengl.com/About).

# Building
The project uses CMake. External libraries (GLFW, libcurl, curlpp) come from [vcpkg](https://vcpkg.io); libsgp4 is downloaded and built automatically; everything else is in `dependencies/`.

```sh
git clone --recursive <repo-url>       # or: git submodule update --init --recursive
```

**Windows** (Visual Studio 2022+ with the "Desktop development with C++" workload, plus vcpkg with `VCPKG_ROOT` set). From a *Developer PowerShell*:
```sh
cmake --preset windows
cmake --build --preset windows
```

**macOS** (Xcode command line tools, CMake and Ninja; libraries from vcpkg or Homebrew):
```sh
cmake --preset mac && cmake --build --preset mac              # vcpkg (VCPKG_ROOT set)
# or, with Homebrew:
brew install cmake ninja glfw curlpp pkg-config
cmake --preset mac-brew && cmake --build --preset mac-brew
```

Run the app **from the repository root** (it loads `resources/`, `.env` and `save_files/` from the current directory), e.g. `cmake --build --preset windows --target run`.

# The Application
- Satellite viewer to display satellites orbiting earth in real time and predict future orbital positions using TLE data with the SGP4 propogation model.
- Allows for user to add multiple satellites via Noard ID.
- User can add multiple observers by their longitude and lattitude. Each observer displays viewing angles to visible satellites in the scene.
- User can save and load different scenes of satellites and observers.
<img width="1792" height="1120" alt="Screenshot 2025-12-12 at 1 43 55 PM" src="https://github.com/user-attachments/assets/3dd7752a-dafd-4c8e-8da4-bbe2923d23d0" />
