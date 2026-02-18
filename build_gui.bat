@echo off
echo Building Queen Solver with GUI...
echo.

REM Load configuration
if exist config.bat (
    call config.bat
    echo Using config.bat for library paths
    echo.
) else (
    echo ================================================================================
    echo ERROR: config.bat not found!
    echo ================================================================================
    echo.
    echo This project requires OpenCV and GLFW libraries.
    echo.
    echo Please follow these steps:
    echo.
    echo 1. Install required libraries:
    echo    - OpenCV 4.9.0 or later: https://opencv.org/releases/
    echo    - GLFW 3.4 or later: https://www.glfw.org/download.html
    echo.
    echo 2. Copy the configuration template:
    echo    copy config.template.bat config.bat
    echo.
    echo 3. Edit config.bat and set your library paths:
    echo    - OPENCV_DIR=C:/path/to/opencv
    echo    - GLFW_DIR=C:/path/to/glfw
    echo.
    echo 4. Run this build script again
    echo.
    echo See README.md for detailed installation instructions.
    echo ================================================================================
    pause
    exit /b 1
)

REM Verify paths exist
if not exist "%OPENCV_DIR%\include\opencv2" (
    echo ERROR: OpenCV not found at %OPENCV_DIR%
    echo Please check your config.bat file
    pause
    exit /b 1
)

if not exist "%GLFW_DIR%\include\GLFW" (
    echo ERROR: GLFW not found at %GLFW_DIR%
    echo Please check your config.bat file
    pause
    exit /b 1
)

REM Create bin directory if it doesn't exist
if not exist bin mkdir bin

cd src

REM Set paths from config
set OPENCV_INCLUDE=-I"%OPENCV_DIR%/include"
set OPENCV_LIBS=-L"%OPENCV_DIR%/x64/mingw/lib" -lopencv_core490 -lopencv_imgproc490 -lopencv_imgcodecs490 -lopencv_highgui490

set IMGUI_DIR=..\imgui
set GLFW_INCLUDE=-I"%GLFW_DIR%/include"
set GLFW_LIBS=-L"%GLFW_DIR%/lib-mingw-w64" -lglfw3 -lopengl32 -lgdi32 -lcomdlg32
set IMGUI_INCLUDE=-I%IMGUI_DIR% -I%IMGUI_DIR%/backends

REM Compile common files
echo Compiling common files...
g++ -std=c++17 -c input.cpp -o input.o
if %ERRORLEVEL% NEQ 0 (
    echo Failed to compile input.cpp
    cd ..
    pause
    exit /b 1
)

g++ -std=c++17 -c bf_queen.cpp -o bf_queen.o
if %ERRORLEVEL% NEQ 0 (
    echo Failed to compile bf_queen.cpp
    cd ..
    pause
    exit /b 1
)

g++ -std=c++17 -c bf_queen_gui.cpp -o bf_queen_gui.o
if %ERRORLEVEL% NEQ 0 (
    echo Failed to compile bf_queen_gui.cpp
    cd ..
    pause
    exit /b 1
)

REM Compile output with OpenCV
echo Compiling output.cpp with OpenCV...
g++ -std=c++17 %OPENCV_INCLUDE% -c output.cpp -o output.o
if %ERRORLEVEL% NEQ 0 (
    echo Failed to compile output.cpp
    echo Check that OpenCV is properly installed
    cd ..
    pause
    exit /b 1
)

REM Compile ImGui sources
echo Compiling ImGui...
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% -c %IMGUI_DIR%/imgui.cpp -o imgui.o
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% -c %IMGUI_DIR%/imgui_draw.cpp -o imgui_draw.o
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% -c %IMGUI_DIR%/imgui_tables.cpp -o imgui_tables.o
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% -c %IMGUI_DIR%/imgui_widgets.cpp -o imgui_widgets.o
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% -c %IMGUI_DIR%/backends/imgui_impl_glfw.cpp -o imgui_impl_glfw.o
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% -c %IMGUI_DIR%/backends/imgui_impl_opengl3.cpp -o imgui_impl_opengl3.o

REM Compile GUI
echo Compiling gui.cpp...
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% %OPENCV_INCLUDE% -c gui.cpp -o gui.o
if %ERRORLEVEL% NEQ 0 (
    echo Failed to compile gui.cpp
    cd ..
    pause
    exit /b 1
)

REM Compile main GUI
echo Compiling main_gui.cpp...
g++ -std=c++17 %IMGUI_INCLUDE% %GLFW_INCLUDE% %OPENCV_INCLUDE% -c main_gui.cpp -o main_gui.o
if %ERRORLEVEL% NEQ 0 (
    echo Failed to compile main_gui.cpp
    cd ..
    pause
    exit /b 1
)

REM Link GUI executable (static C++ runtime, dynamic OpenCV)
echo Linking queen_solver_gui.exe...
g++ -std=c++17 -static-libgcc -static-libstdc++ -o ..\bin\queen_solver_gui.exe main_gui.o gui.o output.o bf_queen_gui.o bf_queen.o input.o imgui.o imgui_draw.o imgui_tables.o imgui_widgets.o imgui_impl_glfw.o imgui_impl_opengl3.o %OPENCV_LIBS% %GLFW_LIBS%

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ================================================================================
    echo Build failed! Check error messages above for details.
    echo ================================================================================
    cd ..
    pause
    exit /b 1
)

cd ..

REM Copy OpenCV DLLs into bin/ for portability
echo.
echo Copying OpenCV DLLs to bin/ for portable distribution...
if exist "%OPENCV_DIR%\x64\mingw\bin\libopencv_core490.dll" (
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\libopencv_core490.dll" bin\ >nul
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\libopencv_imgproc490.dll" bin\ >nul
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\libopencv_imgcodecs490.dll" bin\ >nul
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\libopencv_highgui490.dll" bin\ >nul
    echo   Copied OpenCV DLLs.
) else if exist "%OPENCV_DIR%\x64\mingw\bin\opencv_core490.dll" (
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\opencv_core490.dll" bin\ >nul
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\opencv_imgproc490.dll" bin\ >nul
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\opencv_imgcodecs490.dll" bin\ >nul
    copy /Y "%OPENCV_DIR%\x64\mingw\bin\opencv_highgui490.dll" bin\ >nul
    echo   Copied OpenCV DLLs.
) else (
    echo   WARNING: Could not find OpenCV DLLs in %OPENCV_DIR%\x64\mingw\bin\
    echo   You may need to copy them manually into bin\.
)

echo.
echo ================================================================================
echo Build successful! Executable: bin\queen_solver_gui.exe
echo.
echo The bin/ folder is self-contained. Run directly:
echo   bin\queen_solver_gui.exe
echo ================================================================================
pause
