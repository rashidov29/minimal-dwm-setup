#!/bin/dash

LOCKFILE="/tmp/wallpaper.lock"
WALLPAPER_DIR="$HOME/Pictures/Wallpaper"

if [ -f "$LOCKFILE" ] && kill -0 "$(cat "$LOCKFILE")" 2>/dev/null; then
    kill -USR1 "$(cat "$LOCKFILE")"
    exit 0
fi

echo $$ > "$LOCKFILE"
trap 'rm -f "$LOCKFILE"' EXIT INT TERM
trap 'true' USR1

sleep 1

while true; do
    if [ "$(ls -A "$WALLPAPER_DIR" 2>/dev/null)" ]; then
        WALLPAPER=$(find "$WALLPAPER_DIR" -type f \( -iname "*.jpg" -o -iname "*.jpeg" -o -iname "*.png" -o -iname "*.bmp" \) | shuf -n 1)
        [ -n "$WALLPAPER" ] && xwallpaper --zoom "$WALLPAPER"
    fi
    sleep 120 &
    wait $!
done
