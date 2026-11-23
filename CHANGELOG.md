# Changelog

## [4.1.1] – 2026-11-23

- Debug settings complete in *Common* for every configuration: GDB Server
  type **ST-LINK** (was the J-Link default), connect timeout 20 s,
  host/port localhost:61234 (also passed to the server as `-p`).
- README: table of the debug settings, note about the executable flag
  of the macOS/Linux launchers.

## [4.1.0] – 2026-11-16

- Debugging works on Windows, macOS and Linux without editing paths:
  the GDB server is started by `tools/gdbserver-$(HostOS).cmd`, which finds
  ST-LINK_gdbserver and STM32CubeProgrammer in any default STM32CubeCLT or
  STM32CubeIDE installation.
- Examples: detailed English comments – file header with pins and logic
  levels (`@attention`), numbered steps and a comment on every line.
- Fix: `example_02-userButton_01-controlLED.c` now builds on G071 (IOPENR,
  shield LED pins on port B).
- Fix: `example_03-LCD_I2C_01.c` prints "World!" on row 1 instead of
  overwriting "Hello".

## [4.0.0] – 2026-10-28

Single SEGGER Embedded Studio project for all three supported boards.
Select the target board from the configuration dropdown in the toolbar
(F411 Debug / F407 Debug / G071 Debug).
