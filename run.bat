@echo off
echo ========================================
echo MiniEngine 快速运行脚本
echo ========================================
echo.

if not exist "build\Release\MiniEngine.exe" (
    echo [错误] 未找到可执行文件！
    echo.
    echo 请先运行 build.bat 编译项目。
    echo.
    pause
    exit /b 1
)

echo 启动 MiniEngine...
echo.
cd build\Release
start MiniEngine.exe
cd ..\..

echo 游戏已启动！
echo.
echo 游戏操作：
echo - A/D 键: 左右移动
echo - 空格键: 跳跃
echo - ESC 键: 退出
echo.
