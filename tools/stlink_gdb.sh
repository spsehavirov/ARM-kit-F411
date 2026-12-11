#!/bin/sh
# =============================================================================
#  ST-LINK GDB server launcher for macOS and Linux
#
#  Started by SEGGER Embedded Studio through tools/gdbserver-macos.cmd or
#  tools/gdbserver-linux.cmd (see the GDB Server Command Line in the project).
#
#  Finds ST-LINK_gdbserver and the STM32CubeProgrammer "bin" directory in any
#  default installation and starts the server with the arguments passed by
#  Embedded Studio. Every candidate is test-run first, so a server built for
#  the wrong CPU (e.g. an Intel-only binary on Apple Silicon without Rosetta)
#  is skipped instead of failing silently.
#
#  Search order (first one that actually runs wins):
#    1. STLINK_GDBSERVER / STM32_PROGRAMMER_BIN environment variables (override)
#    2. STM32CubeCLT              /opt/ST/STM32CubeCLT_*  (macOS, newest first)
#                                 /opt/st/stm32cubeclt_*  (Linux, newest first)
#    3. STM32Tools package        /Library/STMicroelectronics/STM32Tools
#    4. STM32CubeIDE plugins      /Applications/STM32CubeIDE.app (macOS)
#                                 /opt/st/stm32cubeide_*         (Linux)
# =============================================================================

GDB=""
CP="$STM32_PROGRAMMER_BIN"
SKIPPED=""

# Prints existing paths from the arguments, newest version first.
newest_first() {
  for p in "$@"; do [ -e "$p" ] && echo "$p"; done | { sort -rV 2>/dev/null || sort -r; }   # older macOS sort has no -V
}

# Succeeds if the binary can really be executed on this machine.
# A wrong-CPU binary gives "Bad CPU type" (macOS) or "Exec format error" (Linux).
runs() {
  [ -x "$1" ] || return 1
  out=$("$1" -h 2>&1)
  rc=$?
  [ $rc -eq 126 ] && return 1
  [ $rc -eq 127 ] && return 1
  case "$out" in
    *"Bad CPU type"*|*"Exec format error"*|*"cannot execute"*|*"Syntax error"*) return 1 ;;
  esac
  return 0
}

# Tries one GDB server candidate; $2 = its matching CubeProgrammer bin dir.
try() {
  [ -n "$GDB" ] && return 0
  [ -e "$1" ] || return 1
  if runs "$1"; then
    GDB="$1"
    [ -z "$CP" ] && [ -n "$2" ] && [ -d "$2" ] && CP="$2"
    return 0
  fi
  SKIPPED="$SKIPPED
  $1"
  return 1
}

# 1. Environment override
[ -n "$STLINK_GDBSERVER" ] && try "$STLINK_GDBSERVER" ""

# 2. STM32CubeCLT (newest version first)
for CLT in $(newest_first /opt/ST/STM32CubeCLT* /opt/st/stm32cubeclt*); do
  try "$CLT/STLink-gdb-server/bin/ST-LINK_gdbserver" "$CLT/STM32CubeProgrammer/bin"
done

# 3. STM32Tools package
try /Library/STMicroelectronics/STM32Tools/gdbserver/bin/ST-LINK_gdbserver \
    /Library/STMicroelectronics/STM32Tools/cubeprogrammer/bin

# 4. STM32CubeIDE plugins (newest first)
for G in $(newest_first \
    /Applications/STM32CubeIDE.app/Contents/Eclipse/plugins/*stlink-gdb-server*/tools/bin/ST-LINK_gdbserver \
    /opt/st/stm32cubeide*/plugins/*stlink-gdb-server*/tools/bin/ST-LINK_gdbserver); do
  try "$G" "$(newest_first "${G%%/plugins/*}"/plugins/*cubeprogrammer*/tools/bin | head -n 1)"
done

# Standalone STM32CubeProgrammer as a fallback for -cp
if [ -z "$CP" ]; then
  CP=$(newest_first \
    /Applications/STMicroelectronics/STM32CubeProgrammer.app/Contents/MacOs/bin \
    /usr/local/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin \
    "$HOME"/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin | head -n 1)
fi

if [ -n "$SKIPPED" ]; then
  echo "WARNING: skipped ST-LINK_gdbserver that cannot run on this machine ($(uname -m)):$SKIPPED" >&2
fi
if [ -z "$GDB" ]; then
  echo "ERROR: no working ST-LINK_gdbserver found." >&2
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
