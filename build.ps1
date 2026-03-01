# PowerShell build script for MiniEngine
$ErrorActionPreference = "Stop"
$LogFile = "D:\C++\MiniEngine\build_log.txt"

"Build started at $(Get-Date)" | Out-File -FilePath $LogFile -Encoding UTF8

try {
    # Step 1: Set up Visual Studio environment
    "=== Setting up Visual Studio environment ===" | Tee-Object -FilePath $LogFile -Append

    $vsPath = "C:\Program Files\Microsoft Visual Studio\18\Community"
    $vcvarsPath = Join-Path $vsPath "VC\Auxiliary\Build\vcvarsall.bat"

    if (-not (Test-Path $vcvarsPath)) {
        throw "Visual Studio not found at $vsPath"
    }

    # Step 2: Clean build directory
    "=== Cleaning build directory ===" | Tee-Object -FilePath $LogFile -Append
    $buildDir = "D:\C++\MiniEngine\build"
    if (Test-Path $buildDir) {
        Get-ChildItem -Path $buildDir -Recurse | Remove-Item -Force -Recurse
    }

    # Step 3: Run CMake and build using cmd with VS environment
    "=== Running CMake and build ===" | Tee-Object -FilePath $LogFile -Append

    $buildScript = @"
call "$vcvarsPath" x64
cd /d "$buildDir"
cmake .. -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
nmake
"@

    $buildScript | Out-File -FilePath "D:\C++\MiniEngine\temp_build.bat" -Encoding ASCII

    $process = Start-Process -FilePath "cmd.exe" -ArgumentList "/c D:\C++\MiniEngine\temp_build.bat" -Wait -PassThru -RedirectStandardOutput "D:\C++\MiniEngine\build_stdout.txt" -RedirectStandardError "D:\C++\MiniEngine\build_stderr.txt" -NoNewWindow

    # Read output
    if (Test-Path "D:\C++\MiniEngine\build_stdout.txt") {
        Get-Content "D:\C++\MiniEngine\build_stdout.txt" | Tee-Object -FilePath $LogFile -Append
    }
    if (Test-Path "D:\C++\MiniEngine\build_stderr.txt") {
        Get-Content "D:\C++\MiniEngine\build_stderr.txt" | Tee-Object -FilePath $LogFile -Append
    }

    if ($process.ExitCode -ne 0) {
        throw "Build failed with exit code $($process.ExitCode)"
    }

    # Step 4: Check for executable
    "=== Checking for executable ===" | Tee-Object -FilePath $LogFile -Append
    $exePath = Join-Path $buildDir "MiniEngine.exe"
    if (Test-Path $exePath) {
        "SUCCESS: MiniEngine.exe created" | Tee-Object -FilePath $LogFile -Append
        "File size: $((Get-Item $exePath).Length) bytes" | Tee-Object -FilePath $LogFile -Append
    } else {
        throw "MiniEngine.exe not found"
    }

    "Build completed successfully at $(Get-Date)" | Tee-Object -FilePath $LogFile -Append

} catch {
    "ERROR: $_" | Tee-Object -FilePath $LogFile -Append
    exit 1
}
