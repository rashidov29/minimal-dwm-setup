#!/bin/sh

export XDG_RUNTIME_DIR=/run/user/$(id -u)
if [ ! -d "$XDG_RUNTIME_DIR" ]; then
    mkdir -p "$XDG_RUNTIME_DIR"
    chmod 700 "$XDG_RUNTIME_DIR"
fi

if [ -z "$DBUS_SESSION_BUS_ADDRESS" ]; then
    exec dbus-run-session "$0" "$@"
fi

export LC_TIME=tr_TR.UTF-8
export PATH="$PATH:/usr/bin:/usr/local/bin"
export KISS_PATH=/var/db/kiss/repo/core:/var/db/kiss/repo/extra:/var/db/kiss/repo/wayland:/var/db/kiss/community/community
export NO_AT_BRIDGE=1
export MALLOC_ARENA_MAX=2

"$HOME/.wallpaper.sh" &

pipewire &
pipewire-pulse &
wireplumber &

slstatus &
exec dwm
