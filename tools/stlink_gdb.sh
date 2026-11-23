#!/bin/sh
# =============================================================================
#  ST-LINK GDB server launcher for macOS and Linux
#
#  Started by SEGGER Embedded Studio through tools/gdbserver-macos.cmd or
#  tools/gdbserver-linux.cmd (see the GDB Server Command Line in the project).
#
#  Finds ST-LINK_gdbserver and the STM32CubeProgrammer "bin" directory in any
#  default installation (newest version wins) and starts the server with the
#  arguments passed by Embedded Studio.
#
#  Search order:
#    1. STLINK_GDBSERVER / STM32_PROGRAMMER_BIN environment variables (override)
#    2. STM32Tools package        /Library/STMicroelectronics/STM32Tools
#    3. STM32CubeCLT              /opt/ST/STM32CubeCLT_*  (macOS)
#                                 /opt/st/stm32cubeclt_*  (Linux)
#    4. STM32CubeIDE plugins      /Applications/STM32CubeIDE.app (macOS)
#                                 /opt/st/stm32cubeide_*         (Linux)
# =============================================================================

GDB="$STLINK_GDBSERVER"
CP="$STM32_PROGRAMMER_BIN"

# Prints the newest existing path from the arguments (globs already expanded).
newest() {
  for p in "$@"; do [ -e "$p" ] && echo "$p"; done | sort -V | tail -n 1
}

# 2. STM32Tools package
if [ -z "$GDB" ] && [ -x /Library/STMicroelectronics/STM32Tools/gdbserver/bin/ST-LINK_gdbserver ]; then
  GDB=/Library/STMicroelectronics/STM32Tools/gdbserver/bin/ST-LINK_gdbserver
  [ -z "$CP" ] && CP=/Library/STMicroelectronics/STM32Tools/cubeprogrammer/bin
fi

# 3. STM32CubeCLT
if [ -z "$GDB" ]; then
  CLT=$(newest /opt/ST/STM32CubeCLT* /opt/st/stm32cubeclt*)
  if [ -n "$CLT" ] && [ -x "$CLT/STLink-gdb-server/bin/ST-LINK_gdbserver" ]; then
    GDB="$CLT/STLink-gdb-server/bin/ST-LINK_gdbserver"
    [ -z "$CP" ] && CP="$CLT/STM32CubeProgrammer/bin"
  fi
fi

# 4. STM32CubeIDE plugins
if [ -z "$GDB" ]; then
  GDB=$(newest \
    /Applications/STM32CubeIDE.app/Contents/Eclipse/plugins/*stlink-gdb-server*/tools/bin/ST-LINK_gdbserver \
    /opt/st/stm32cubeide*/plugins/*stlink-gdb-server*/tools/bin/ST-LINK_gdbserver)
  if [ -n "$GDB" ] && [ -z "$CP" ]; then
    CP=$(newest "${GDB%%/plugins/*}"/plugins/*cubeprogrammer*/tools/bin)
  fi
fi

# Standalone STM32CubeProgrammer as a fallback for -cp
if [ -z "$CP" ]; then
  CP=$(newest \
    /Applications/STMicroelectronics/STM32CubeProgrammer.app/Contents/MacOs/bin \
    /usr/local/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin \
    "$HOME"/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin)
fi

if [ -z "$GDB" ]; then
  echo "ERROR: ST-LINK_gdbserver not found." >&2
  echo "       Install STM32CubeCLT (or STM32CubeIDE) with default settings." >&2
  exit 1
fi
if [ -z "$CP" ]; then
  echo "ERROR: STM32CubeProgrammer not found (needed by ST-LINK_gdbserver -cp)." >&2
  exit 1
fi

echo "ST-LINK GDB server: $GDB" >&2
echo "CubeProgrammer:     $CP" >&2

# exec = the server replaces this script, so Embedded Studio can stop it directly.
exec "$GDB" -cp "$CP" "$@"
