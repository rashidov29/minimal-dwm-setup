#!/bin/dash

DIR="$HOME/Pictures/Screenshots"
mkdir -p "$DIR"

FILENAME="$DIR/screenshot_$(date +'%Y-%m-%d_%H-%M-%S').png"

FONTS="Cozette Vector:pixelsize=16"
BG="#0e1613"
FG="#dce5de"
SELBG="#9fc08c"
SELFG="#0e1613"

MENU="Select Area -> Copy to Clipboard
Select Area -> Save to File
Select Area -> Copy & Save
Full Screen -> Copy to Clipboard
Full Screen -> Save to File
Full Screen -> Copy & Save
Full Screen (5s Delay) -> Copy & Save"

CHOSEN=$(printf "%s" "$MENU" | dmenu -b -fn "$FONTS" -nb "$BG" -nf "$FG" -sb "$SELBG" -sf "$SELFG" -i -p "Screenshot:")

case "$CHOSEN" in
    "Select Area -> Copy to Clipboard")
        maim -s | xclip -selection clipboard -t image/png
        ;;
    "Select Area -> Save to File")
        maim -s "$FILENAME"
        ;;
    "Select Area -> Copy & Save")
        maim -s "$FILENAME" && xclip -selection clipboard -t image/png -i "$FILENAME"
        ;;
    "Full Screen -> Copy to Clipboard")
        maim | xclip -selection clipboard -t image/png
        ;;
    "Full Screen -> Save to File")
        maim "$FILENAME"
        ;;
    "Full Screen -> Copy & Save")
        maim "$FILENAME" && xclip -selection clipboard -t image/png -i "$FILENAME"
        ;;
    "Full Screen (5s Delay) -> Copy & Save")
        sleep 5 && maim "$FILENAME" && xclip -selection clipboard -t image/png -i "$FILENAME"
        ;;
esac
