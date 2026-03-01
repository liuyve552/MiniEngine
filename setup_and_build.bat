@echo off
echo ========================================
echo MiniEngine - 自动下载 SFML 并编译
echo ========================================
echo.

REM 检查是否已有 SFML
if exist "C:\SFML-2.6.1\" (
    echo [信息] SFML 已存在，跳过下载
    goto :compile
)

echo [1/3] 下载 SFML 2.6.1...
echo.
echo 正在下载 SFML 库（约 50 MB）...
echo 这可能需要几分钟，请耐心等待...
echo.

REM 使用 PowerShell 下载 SFML
powershell -Command "& {[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri 'https://www.sfml-dev.org/files/SFML-2.6.1-windows-vc17-64-bit.zip' -OutFile '%TEMP%\SFML-2.6.1.zip'}"

if errorlevel 1 (
    echo.
    echo [错误] 下载失败！
    echo.
    echo 请手动下载：
    echo 1. 访问: https://www.sfml-dev.org/download/sfml/2.6.1/
    echo 2. 下载: Visual C++ 17 (2022) - 64-bit
    echo 3. 解压到: C:\SFML-2.6.1\
    echo.
    pause
    exit /b 1
)

echo [2/3] 解压 SFML...
powershell -Command "Expand-Archive -Path '%TEMP%\SFML-2.6.1.zip' -DestinationPath 'C:\' -Force"

REM 重命名文件夹
if exist "C:\SFML-2.6.1-windows-vc17-64-bit\" (
    move "C:\SFML-2.6.1-windows-vc17-64-bit" "C:\SFML-2.6.1"
)

echo SFML 安装完成！
echo.

:compile
echo [3/3] 编译 MiniEngine...
echo.

cd /d "%~dp0"
if not exist "build" mkdir build
cd build

echo 配置 CMake...
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo.
    echo [错误] CMake 配置失败！
    echo.
    echo 可能的原因：
    echo 1. Visual Studio 2022 未安装
    echo 2. 缺少 C++ 开发工具
    echo.
    echo 请尝试手动编译：
    echo 1. 打开 "Developer Command Prompt for VS 2022"
    echo 2. cd D:\C++\MiniEngine\build
    echo 3. cmake .. -G "Visual Studio 17 2022" -A x64
    echo 4. cmake --build . --config Release
    echo.
    pause
    exit /b 1
)

echo.
echo 编译项目...
cmake --build . --config Release
if errorlevel 1 (
    echo.
    echo [错误] 编译失败！
    echo 请检查上面的错误信息。
    echo.
    pause
    exit /b 1
)

echo.
echo ========================================
echo 编译成功！
echo ========================================
echo.
echo 可执行文件: build\Release\MiniEngine.exe
echo.
echo 按任意键启动游戏...
pause > nul

cd Release
start MiniEngine.exe
cd ..\..

echo.
echo 游戏已启动！
echo.
echo 操作说明：
echo - A/D: 左右移动
echo - 空格: 跳跃
echo - ESC: 退出
echo.
pause
