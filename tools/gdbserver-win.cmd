@echo off
rem ===========================================================================
rem  ST-LINK GDB server launcher for Windows
rem
rem  Started by SEGGER Embedded Studio as "tools/gdbserver-$(HostOS).cmd"
rem  ($(HostOS) = win). Finds ST-LINK_gdbserver.exe and the STM32CubeProgrammer
rem  "bin" directory in any default installation and starts the server with
rem  the arguments passed by Embedded Studio.
rem
rem  Search order:
rem    1. STLINK_GDBSERVER / STM32_PROGRAMMER_BIN environment variables (override)
rem    2. STM32CubeCLT      C:\ST\STM32CubeCLT_*
rem    3. STM32CubeIDE      C:\ST\STM32CubeIDE_*\STM32CubeIDE\plugins
rem    4. STM32CubeProgrammer (standalone) for -cp only
rem  With several versions installed, the last one in alphabetical order wins.
rem ===========================================================================
setlocal EnableExtensions

set "GDB=%STLINK_GDBSERVER%"
set "CP=%STM32_PROGRAMMER_BIN%"

rem --- STM32CubeCLT ---
if not defined GDB (
  for /d %%D in ("C:\ST\STM32CubeCLT*") do (
    if exist "%%~D\STLink-gdb-server\bin\ST-LINK_gdbserver.exe" (
      set "GDB=%%~D\STLink-gdb-server\bin\ST-LINK_gdbserver.exe"
      set "CLTCP=%%~D\STM32CubeProgrammer\bin"
    )
  )
)
if not defined CP if defined CLTCP set "CP=%CLTCP%"

rem --- STM32CubeIDE plugins ---
if not defined GDB (
  for /d %%I in ("C:\ST\STM32CubeIDE*") do (
    for /d %%P in ("%%~I\STM32CubeIDE\plugins\*stlink-gdb-server*") do (
      if exist "%%~P\tools\bin\ST-LINK_gdbserver.exe" (
        set "GDB=%%~P\tools\bin\ST-LINK_gdbserver.exe"
        set "IDEDIR=%%~I"
      )
    )
  )
)
if not defined CP if defined IDEDIR (
  for /d %%P in ("%IDEDIR%\STM32CubeIDE\plugins\*cubeprogrammer*") do set "CP=%%~P\tools\bin"
)

rem --- Standalone STM32CubeProgrammer (only for -cp) ---
if not defined CP if exist "%ProgramFiles%\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin" (
  set "CP=%ProgramFiles%\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin"
)

if not defined GDB (
  echo ERROR: ST-LINK_gdbserver.exe not found. 1>&2
  echo        Install STM32CubeCLT or STM32CubeIDE with default settings. 1>&2
  exit /b 1
)
if not defined CP (
  echo ERROR: STM32CubeProgrammer not found - needed by ST-LINK_gdbserver -cp. 1>&2
  exit /b 1
)

echo ST-LINK GDB server: %GDB% 1>&2
echo CubeProgrammer:     %CP% 1>&2

rem Windows cannot hand the process over to the server like "exec" on macOS/Linux.
rem If a previous debug session left a server running, stop it so the port is free.
taskkill /im ST-LINK_gdbserver.exe /f >nul 2>&1

"%GDB%" -cp "%CP%" %*
exit /b %ERRORLEVEL%
