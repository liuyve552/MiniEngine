@echo off
chcp 65001 >nul
echo ========================================
echo MiniEngine 自动编译脚本
echo ========================================
echo.

REM 设置 Visual Studio 环境
echo [1/4] 正在设置 Visual Studio 环境...
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
if errorlevel 1 (
    echo 错误: 无法找到 Visual Studio
    echo 请确保已安装 Visual Studio 并包含 C++ 桌面开发工具
    pause
    exit /b 1
)
echo ✓ Visual Studio 环境配置成功
echo.

REM 清理并创建 build 目录
echo [2/4] 正在清理 build 目录...
cd /d "%~dp0"
if exist build (
    rmdir /s /q build
)
mkdir build
cd build
echo ✓ build 目录已准备就绪
echo.

REM 运行 CMake 配置
echo [3/4] 正在运行 CMake 配置...
cmake .. -G "Ninja" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo.
    echo CMake 配置失败，尝试使用 NMake Makefiles...
    cmake .. -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
    if errorlevel 1 (
        echo.
        echo 错误: CMake 配置失败
        echo 请检查:
        echo   1. SFML 是否正确安装在 C:\SFML-2.6.1\
        echo   2. CMakeLists.txt 是否存在
        pause
        exit /b 1
    )
)
echo ✓ CMake 配置成功
echo.

REM 编译项目
echo [4/4] 正在编译项目...
cmake --build . --config Release
if errorlevel 1 (
    echo.
    echo 错误: 编译失败
    pause
    exit /b 1
)
echo ✓ 编译成功
echo.

echo ========================================
echo 编译完成！
echo ========================================
echo.
echo 可执行文件位置: %CD%\MiniEngine.exe
echo.
echo 按任意键运行游戏...
pause >nul

REM 运行游戏
echo.
echo 正在启动 MiniEngine...
MiniEngine.exe
