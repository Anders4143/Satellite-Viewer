cmake_minimum_required(VERSION 3.21)

project(SatelliteViewer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(DEPS_DIR    "${CMAKE_SOURCE_DIR}/dependencies")
set(DEPS_INC    "${DEPS_DIR}/include")
set(DEPS_SRC    "${DEPS_DIR}/library_src")
set(IMGUI_DIR   "${DEPS_INC}/imgui")

if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp")
    message(FATAL_ERROR
        "Dear ImGui submodule is missing. Run:\n"
        "  git submodule update --init --recursive")
endif()

# ---------------------------------------------------------------------------
# External packages (provided by vcpkg on Windows; vcpkg or Homebrew on macOS)
# ---------------------------------------------------------------------------
find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(CURL REQUIRED)

# curlpp: vcpkg ships a CMake config; Homebrew only ships a pkg-config file.
find_package(unofficial-curlpp CONFIG QUIET)
if(TARGET unofficial::curlpp::curlpp)
    set(CURLPP_TARGET unofficial::curlpp::curlpp)
else()
    # Homebrew's curlpp.pc has broken relative paths (-Iinclude -Llib), so
    # locate the header and library directly instead of using pkg-config.
    find_path(CURLPP_INCLUDE_DIR curlpp/cURLpp.hpp REQUIRED)
    find_library(CURLPP_LIBRARY curlpp REQUIRED)
    add_library(curlpp_external UNKNOWN IMPORTED)
    set_target_properties(curlpp_external PROPERTIES
        IMPORTED_LOCATION "${CURLPP_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${CURLPP_INCLUDE_DIR}")
    set(CURLPP_TARGET curlpp_external)
endif()

# ---------------------------------------------------------------------------
# libsgp4 — fetched from source and built as a static library.
# Pinned to the commit the project's headers were originally taken from.
# SOURCE_SUBDIR points at a folder with no CMakeLists.txt so that upstream's
# own build (examples, global warning flags) is not pulled in.
#
# cmake/patches/libsgp4-omm-elements.patch adds constructors that build
# OrbitalElements and SGP4 from plain values instead of a TLE, so satellites
# can be loaded from OMM data (which supports catalog numbers above 99999).
# ---------------------------------------------------------------------------
include(FetchContent)
find_package(Git REQUIRED)
FetchContent_Declare(sgp4
    GIT_REPOSITORY https://github.com/dnwrnr/sgp4.git
    GIT_TAG        147b1ae7cfbd5608ba78f4af29f6ba8e364e3b1b
    PATCH_COMMAND  "${CMAKE_COMMAND}"
                   "-DGIT_EXECUTABLE=${GIT_EXECUTABLE}"
                   "-DPATCH_FILE=${CMAKE_CURRENT_SOURCE_DIR}/cmake/patches/libsgp4-omm-elements.patch"
                   -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/apply_patch.cmake"
    SOURCE_SUBDIR  do-not-build-upstream)
FetchContent_MakeAvailable(sgp4)

file(GLOB SGP4_SOURCES CONFIGURE_DEPENDS "${sgp4_SOURCE_DIR}/libsgp4/*.cc")
add_library(sgp4 STATIC ${SGP4_SOURCES})
target_include_directories(sgp4 PUBLIC "${sgp4_SOURCE_DIR}")
target_compile_features(sgp4 PUBLIC cxx_std_17)

# ---------------------------------------------------------------------------
# glad (OpenGL loader)
# ---------------------------------------------------------------------------
add_library(glad STATIC "${DEPS_SRC}/glad/glad.c")
target_include_directories(glad PUBLIC "${DEPS_INC}")

# ---------------------------------------------------------------------------
# Dear ImGui (git submodule) with GLFW + OpenGL3 backends
# ---------------------------------------------------------------------------
add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_demo.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_glfw.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp")
target_include_directories(imgui PUBLIC "${IMGUI_DIR}" "${IMGUI_DIR}/backends")
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

# ---------------------------------------------------------------------------
# The application
# ---------------------------------------------------------------------------
# LearnGLModel / LearnGLMesh are intentionally left out: they are unused and
# are the only code that needs Assimp.
add_executable(SatelliteViewer
    src/main.cpp
    "${DEPS_SRC}/camera/camera.cpp"
    "${DEPS_SRC}/shader/shader.cpp"
    "${DEPS_SRC}/stb_image/stb_image.cpp"
    "${DEPS_SRC}/my_libraries/ApiHandler.cpp"
    "${DEPS_SRC}/my_libraries/arrow.cpp"
    "${DEPS_SRC}/my_libraries/circle.cpp"
    "${DEPS_SRC}/my_libraries/earth.cpp"
    "${DEPS_SRC}/my_libraries/line.cpp"
    "${DEPS_SRC}/my_libraries/mesh.cpp"
    "${DEPS_SRC}/my_libraries/model.cpp"
    "${DEPS_SRC}/my_libraries/omm.cpp"
    "${DEPS_SRC}/my_libraries/points.cpp"
    "${DEPS_SRC}/my_libraries/scene.cpp"
    "${DEPS_SRC}/my_libraries/sphere.cpp"
    "${DEPS_SRC}/my_libraries/triangle.cpp")

target_include_directories(SatelliteViewer PRIVATE "${DEPS_INC}")

target_link_libraries(SatelliteViewer PRIVATE
    glad
    imgui
    sgp4
    glfw
    OpenGL::GL
    CURL::libcurl
    ${CURLPP_TARGET}
    Threads::Threads)

# M_PI is not standard C++; MSVC only defines it with _USE_MATH_DEFINES.
target_compile_definitions(SatelliteViewer PRIVATE _USE_MATH_DEFINES)

if(WIN32)
    # <windows.h> (pulled in by curl) defines min/max macros that break
    # std::min/std::max, e.g. in libsgp4's DateTime.h.
    target_compile_definitions(SatelliteViewer PRIVATE NOMINMAX)
endif()

if(MSVC)
    target_compile_options(SatelliteViewer PRIVATE /W3 /utf-8 /permissive-)
else()
    target_compile_options(SatelliteViewer PRIVATE -Wall -Wextra)
endif()

if(APPLE)
    # Apple marks OpenGL as deprecated; silence the flood of warnings.
    target_compile_definitions(SatelliteViewer PRIVATE GL_SILENCE_DEPRECATION)
    target_compile_definitions(imgui PRIVATE GL_SILENCE_DEPRECATION)
endif()

# The app loads resources/, .env, cookies.txt and save_files/ relative to the
# current working directory, so run it from the repository root.
set_target_properties(SatelliteViewer PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

add_custom_target(run
    COMMAND SatelliteViewer
    DEPENDS SatelliteViewer
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    USES_TERMINAL
    COMMENT "Running SatelliteViewer from the repository root")

# ---------------------------------------------------------------------------
# omm_check — a console program that checks the OMM code path against the
# TLE path on Vallado's SGP4 verification cases. Not built by default:
#   cmake --build --preset <preset> --target omm_check
# Needs no network or OpenGL.
# ---------------------------------------------------------------------------
add_executable(omm_check EXCLUDE_FROM_ALL
    tools/omm_check.cpp
    "${DEPS_SRC}/my_libraries/omm.cpp")
target_include_directories(omm_check PRIVATE "${DEPS_INC}")
target_link_libraries(omm_check PRIVATE sgp4)
target_compile_definitions(omm_check PRIVATE
    "SGP4_VER_TLE=\"${sgp4_SOURCE_DIR}/SGP4-VER.TLE\"")
if(WIN32)
    target_compile_definitions(omm_check PRIVATE NOMINMAX)
endif()
if(MSVC)
    target_compile_options(omm_check PRIVATE /W3 /utf-8 /permissive-)
else()
    target_compile_options(omm_check PRIVATE -Wall -Wextra)
endif()
