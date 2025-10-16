@echo off
echo Compiling Vulkan shaders...

REM Check if glslc is available
where glslc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo Error: glslc not found. Please install Vulkan SDK or add it to PATH.
    echo Download from: https://vulkan.lunarg.com/sdk/home
    pause
    exit /b 1
)

REM Create output directory
if not exist "src\main\cpp\shaders\compiled" mkdir "src\main\cpp\shaders\compiled"

REM Compile vertex shader
echo Compiling vertex shader...
glslc -fshader-stage=vertex src\main\cpp\shaders\gaussian_vertex.vert -o src\main\cpp\shaders\compiled\gaussian_vertex.vert.spv
if %ERRORLEVEL% NEQ 0 (
    echo Error compiling vertex shader
    pause
    exit /b 1
)

REM Compile geometry shader
echo Compiling geometry shader...
glslc -fshader-stage=geometry src\main\cpp\shaders\gaussian_geometry.geom -o src\main\cpp\shaders\compiled\gaussian_geometry.geom.spv
if %ERRORLEVEL% NEQ 0 (
    echo Error compiling geometry shader
    pause
    exit /b 1
)

REM Compile fragment shader
echo Compiling fragment shader...
glslc -fshader-stage=fragment src\main\cpp\shaders\gaussian_fragment.frag -o src\main\cpp\shaders\compiled\gaussian_fragment.frag.spv
if %ERRORLEVEL% NEQ 0 (
    echo Error compiling fragment shader
    pause
    exit /b 1
)

echo All shaders compiled successfully!
pause
