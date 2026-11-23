#!/bin/sh
# Linux entry point for the ST-LINK GDB server (shell script despite the .cmd name).
#
# The project starts "tools/gdbserver-$(HostOS).cmd", where Embedded Studio
# replaces $(HostOS) with win / macos / linux. Windows can only run batch files
# that end in .cmd, so all three entry points share that extension.
# The real work is done in stlink_gdb.sh.
exec /bin/sh "$(dirname "$0")/stlink_gdb.sh" "$@"
