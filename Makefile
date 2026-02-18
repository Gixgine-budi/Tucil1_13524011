# Makefile for Queen Solver (GUI)
# Reads library paths from config.mk

# Load configuration
-include config.mk

# Check if config exists
ifndef OPENCV_DIR
    $(error config.mk not found! Copy config.template.mk to config.mk and set your library paths. See README.md)
endif

ifndef GLFW_DIR
    $(error GLFW_DIR not defined in config.mk! Please set your GLFW installation path.)
endif

# Compiler and flags
ifdef CXX_OVERRIDE
    CXX = $(CXX_OVERRIDE)
else
    CXX = g++
endif

CXXFLAGS = -std=c++17 -Wall -Wextra

# Directory structure
SRC_DIR = src
BIN_DIR = bin
IMGUI_DIR = imgui

# Include paths
OPENCV_INCLUDE = -I$(OPENCV_DIR)/include
GLFW_INCLUDE = -I$(GLFW_DIR)/include
IMGUI_INCLUDE = -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends

# Library paths (dynamic OpenCV, static C++ runtime)
OPENCV_LIBS = -L$(OPENCV_DIR)/x64/mingw/lib -lopencv_core490 -lopencv_imgproc490 -lopencv_imgcodecs490 -lopencv_highgui490
GLFW_LIBS = -L$(GLFW_DIR)/lib-mingw-w64 -lglfw3 -lopengl32 -lgdi32 -lcomdlg32
STATIC_CXX = -static-libgcc -static-libstdc++

LDFLAGS = $(OPENCV_LIBS) $(GLFW_LIBS) $(STATIC_CXX)

# ImGui source files
IMGUI_SOURCES = $(IMGUI_DIR)/imgui.cpp \
                $(IMGUI_DIR)/imgui_draw.cpp \
                $(IMGUI_DIR)/imgui_tables.cpp \
                $(IMGUI_DIR)/imgui_widgets.cpp \
                $(IMGUI_DIR)/backends/imgui_impl_glfw.cpp \
                $(IMGUI_DIR)/backends/imgui_impl_opengl3.cpp

# Source files
COMMON_SRCS = $(SRC_DIR)/input.cpp $(SRC_DIR)/bf_queen.cpp
GUI_SRCS = $(SRC_DIR)/output.cpp $(SRC_DIR)/bf_queen_gui.cpp $(SRC_DIR)/gui.cpp $(SRC_DIR)/main_gui.cpp

# Object files
COMMON_OBJS = $(COMMON_SRCS:.cpp=.o)
GUI_OBJS = $(GUI_SRCS:.cpp=.o)
IMGUI_OBJS = $(IMGUI_SOURCES:.cpp=.o)

# Output executable
GUI_TARGET = $(BIN_DIR)/queen_solver_gui.exe

.PHONY: all clean gui run-gui help setup package

all: $(BIN_DIR) gui package

# Create bin directory
$(BIN_DIR):
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

# Setup check
setup:
	@echo Checking configuration...
	@if not exist config.mk ( \
		echo ERROR: config.mk not found! && \
		echo. && \
		echo Please run: && \
		echo   copy config.template.mk config.mk && \
		echo. && \
		echo Then edit config.mk with your library paths. && \
		echo See README.md for help. && \
		exit 1 \
	)
	@echo Configuration found!

# GUI version
gui: $(BIN_DIR) $(GUI_TARGET)

$(GUI_TARGET): $(GUI_OBJS) $(COMMON_OBJS) $(IMGUI_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Copy OpenCV DLLs into bin/ for portable distribution
package: gui
	@echo Copying OpenCV DLLs to bin/...
	@copy /Y "$(OPENCV_DIR)\x64\mingw\bin\*.dll" $(BIN_DIR)\ >nul 2>nul || echo   Note: Could not copy DLLs automatically. Copy OpenCV DLLs to bin\ manually.

# Compile rules for source files
$(SRC_DIR)/input.o: $(SRC_DIR)/input.cpp $(SRC_DIR)/input.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(SRC_DIR)/bf_queen.o: $(SRC_DIR)/bf_queen.cpp $(SRC_DIR)/bf_queen.h $(SRC_DIR)/input.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(SRC_DIR)/bf_queen_gui.o: $(SRC_DIR)/bf_queen_gui.cpp $(SRC_DIR)/bf_queen_gui.h $(SRC_DIR)/bf_queen.h $(SRC_DIR)/input.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(SRC_DIR)/output.o: $(SRC_DIR)/output.cpp $(SRC_DIR)/output.h $(SRC_DIR)/input.h
	$(CXX) $(CXXFLAGS) $(OPENCV_INCLUDE) -c $< -o $@

$(SRC_DIR)/gui.o: $(SRC_DIR)/gui.cpp $(SRC_DIR)/gui.h $(SRC_DIR)/output.h $(SRC_DIR)/bf_queen_gui.h
	$(CXX) $(CXXFLAGS) $(IMGUI_INCLUDE) $(GLFW_INCLUDE) $(OPENCV_INCLUDE) -c $< -o $@

$(SRC_DIR)/main_gui.o: $(SRC_DIR)/main_gui.cpp $(SRC_DIR)/gui.h
	$(CXX) $(CXXFLAGS) $(IMGUI_INCLUDE) $(GLFW_INCLUDE) $(OPENCV_INCLUDE) -c $< -o $@

# Compile rules for ImGui
$(IMGUI_DIR)/%.o: $(IMGUI_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(IMGUI_INCLUDE) $(GLFW_INCLUDE) -c $< -o $@

$(IMGUI_DIR)/backends/%.o: $(IMGUI_DIR)/backends/%.cpp
	$(CXX) $(CXXFLAGS) $(IMGUI_INCLUDE) $(GLFW_INCLUDE) -c $< -o $@

# Clean
clean:
	cd $(SRC_DIR) && del /Q *.o 2>nul || exit 0
	cd $(IMGUI_DIR) && del /Q *.o 2>nul || exit 0
	cd $(IMGUI_DIR)\backends && del /Q *.o 2>nul || exit 0
	if exist $(BIN_DIR) del /Q $(BIN_DIR)\*.exe 2>nul || exit 0
	if exist $(BIN_DIR) del /Q $(BIN_DIR)\*.dll 2>nul || exit 0

# Run target (DLLs are in bin/ alongside exe, no PATH needed)
run-gui: gui
	$(BIN_DIR)\queen_solver_gui.exe

# Help
help:
	@echo Queen Solver - Build System
	@echo ============================
	@echo.
	@echo FIRST TIME SETUP:
	@echo   1. copy config.template.mk config.mk
	@echo   2. Edit config.mk with your library paths
	@echo   3. See README.md for installation help
	@echo.
	@echo Available targets:
	@echo   all           - Build and package (copy DLLs)
	@echo   gui           - Build GUI version only
	@echo   package       - Copy OpenCV DLLs into bin/
	@echo   clean         - Remove all build files
	@echo   run-gui       - Build and run GUI version
	@echo   setup         - Check if config.mk exists
	@echo   help          - Show this help message
	@echo.
	@echo Directory structure:
	@echo   Source files: src/
	@echo   Executables:  bin/ (exe + DLLs)
	@echo   ImGui:        imgui/
