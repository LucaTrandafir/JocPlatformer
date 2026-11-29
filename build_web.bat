@echo off
echo ========================================================
echo   Building Craciun la UniTBV for Web (WebAssembly)
echo ========================================================

call C:\raylib\emsdk\emsdk_env.bat
if not exist docs mkdir docs

em++ src/main.cpp -Isrc -IC:\raylib\raylib\src -o docs/index.html -Os -Wall -D_DEFAULT_SOURCE -DPLATFORM_WEB -s USE_GLFW=3 -s TOTAL_MEMORY=67108864 C:\raylib\raylib\src\libraylib.web.a --shell-file web_shell.html

if %errorlevel% neq 0 (
    echo [ERROR] Web build failed!
    exit /b %errorlevel%
)

echo [SUCCESS] Web build generated in docs/ (index.html, index.js, index.wasm)
