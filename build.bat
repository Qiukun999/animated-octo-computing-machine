@echo off
chcp 65001 >nul

set "VS2026=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
set "VS2022=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
set "VS2019=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
set "VSWHERE=C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"

if defined VSCMD_VER (
    echo Visual Studio environment already initialized
) else (
    if exist "%VS2026%" (
        call "%VS2026%"
    ) else if exist "%VS2022%" (
        call "%VS2022%"
    ) else if exist "%VS2019%" (
        call "%VS2019%"
    ) else if exist "%VSWHERE%" (
        for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
            if exist "%%i\VC\Auxiliary\Build\vcvars64.bat" call "%%i\VC\Auxiliary\Build\vcvars64.bat"
        )
    )
)

where cl >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo Error: C++ build tools not found.
    echo Open Visual Studio Installer, click Modify, and install "Desktop development with C++".
    pause
    exit /b 1
)

if not exist "bin" mkdir bin

cl /EHsc /std:c++14 /O2 /utf-8 ^
   /I"include" ^
   /D_WIN32_WINNT=0x0601 ^
   /DASIO_STANDALONE ^
   /DASIO_DISABLE_SSL ^
   src\backend\main.cpp ^
   src\backend\database.cpp ^
   include\sqlite3.c ^
   /Fe:bin\pdp_server.exe ^
   /link ws2_32.lib

if %ERRORLEVEL% EQU 0 (
    echo Compilation successful!
    xcopy /E /I /Y src\frontend bin\frontend >nul 2>&1
    xcopy /E /I /Y src\database bin\src\database >nul 2>&1
    echo Run: cd bin ^&^& pdp_server.exe
) else (
    echo Compilation failed!
)

pause
