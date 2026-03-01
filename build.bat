@echo off
echo ========================================
echo MiniEngine 编译脚本
echo ========================================
echo.

REM 检查 SFML 是否存在
if not exist "C:\SFML-2.6.1\" (
    echo [错误] 未找到 SFML 库！
    echo.
    echo 请先下载 SFML 2.6.1:
    echo 1. 访问: https://www.sfml-dev.org/download/sfml/2.6.1/
    echo 2. 下载: Visual C++ 17 (2022) - 64-bit
    echo 3. 解压到: C:\SFML-2.6.1\
    echo.
    pause
    exit /b 1
)

echo [1/4] 清理旧的构建文件...
if exist build\CMakeCache.txt (
    del /Q build\CMakeCache.txt
)

echo [2/4] 配置 CMake 项目...
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo.
    echo [错误] CMake 配置失败！
    echo.
    echo 可能的原因：
    echo 1. Visual Studio 2022 未正确安装
    echo 2. 缺少 "使用 C++ 的桌面开发" 组件
    echo.
    echo 解决方案：
    echo 1. 打开 Visual Studio Installer
    echo 2. 点击 "修改"
    echo 3. 勾选 "使用 C++ 的桌面开发"
    echo 4. 点击 "修改" 安装
    echo.
    pause
    exit /b 1
)

echo [3/4] 编译项目（Release 模式）...
cmake --build . --config Release
if errorlevel 1 (
    echo.
    echo [错误] 编译失败！
    echo 请检查上面的错误信息。
    echo.
    pause
    exit /b 1
)

echo [4/4] 编译完成！
echo.
echo ========================================
echo 编译成功！
echo ========================================
echo.
echo 可执行文件位置: build\Release\MiniEngine.exe
echo.
echo 按任意键运行游戏...
pause > nul

cd Release
start MiniEngine.exe
cd ..\..

echo.
echo 游戏已启动！
echo.
echo 游戏操作：
echo - A/D 键: 左右移动
echo - 空格键: 跳跃
echo - ESC 键: 退出
echo.
pause
