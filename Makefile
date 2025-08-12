# Compiler and flags
CXX = clang++
CXXFLAGS = -std=c++17 \
-fdiagnostics-color=always \
-Wall \
-Idependencies/include \
-Idependencies/include/imgui \
-Idependencies/include/imgui/backends \
-Wl,-rpath,/usr/local/lib 


# Source directories
SRC_DIR = src
DEPS_SRC = dependencies/library_src
IMGUI_SRC = dependencies/include/imgui

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.cpp) \
	$(wildcard $(DEPS_SRC)/*/*.c) \
	$(wildcard $(DEPS_SRC)/*/*.cpp) \
	$(IMGUI_SRC)/imgui_demo.cpp \
	$(IMGUI_SRC)/imgui.cpp \
	$(IMGUI_SRC)/imgui_draw.cpp \
	$(IMGUI_SRC)/imgui_tables.cpp \
	$(IMGUI_SRC)/imgui_widgets.cpp \
	$(IMGUI_SRC)/backends/imgui_impl_glfw.cpp \
	$(IMGUI_SRC)/backends/imgui_impl_opengl3.cpp

# Output
OUT_EXE = main

# Libraries
LIBS = -lglfw -lsgp4s -lcurlpp -lcurl -framework OpenGL

# Create output directory if missing
$(OUT_EXE): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)


FILES = src/main.cpp \
dependencies/include/my_libraries/*.h \
dependencies/include/camera/camera.h \
dependencies/include/shader/shader.h \
dependencies/library_src/my_libraries/*.cpp \
dependencies/library_src/camera/camera.cpp \
dependencies/library_src/shader/shader.cpp 
# counts the lines in all the files i created
.PHONY: lines
lines:
	wc -l $(FILES)

# Clean rule
.PHONY: clean
clean:
	rm -rf $(OUT_EXE)