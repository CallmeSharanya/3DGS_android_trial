@echo off
echo Building 3D Gaussian Splatting Android App...

REM Compile shaders first
echo Step 1: Compiling Vulkan shaders...
call compile_shaders.bat
if %ERRORLEVEL% NEQ 0 (
    echo Shader compilation failed!
    pause
    exit /b 1
)

REM Build the Android app
echo Step 2: Building Android app...
call gradlew assembleDebug
if %ERRORLEVEL% NEQ 0 (
    echo Android build failed!
    pause
    exit /b 1
)

echo Build completed successfully!
echo You can now install the APK on your device.
pause
