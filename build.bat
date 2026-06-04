@echo off
chcp 65001 >nul

REM 检查是否已经初始化过 Visual Studio 环境
if defined VSCMD_VER (
    echo Visual Studio environment already initialized
) else (
    set "VS2022=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    set "VS2019=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"

    if exist "%VS2022%" (
        call "%VS2022%"
    ) else if exist "%VS2019%" (
        call "%VS2019%"
    ) else (
        echo Error: Visual Studio not found
        pause
        exit /b 1
    )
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
