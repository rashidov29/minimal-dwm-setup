#!/bin/sh
set -eu

DOTFILES_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
HOME_SRC="$DOTFILES_DIR/home"

link_tree() {
    src_root=$1
    dst_root=$2
    (
        cd "$src_root"
        find . \( -type f -o -type l \) -print | while IFS= read -r rel; do
            rel=${rel#./}
            src="$src_root/$rel"
            dst="$dst_root/$rel"
            mkdir -p "$(dirname "$dst")"
            if [ -e "$dst" ] && [ ! -L "$dst" ]; then
                mv "$dst" "$dst.bak"
            fi
            ln -sfn "$src" "$dst"
        done
    )
}

case "${1:-link}" in
    link)
        link_tree "$HOME_SRC" "$HOME"
        ;;
    build)
        for dir in dwm st slstatus; do
            make -C "$DOTFILES_DIR/$dir" clean all
        done
        ;;
    install)
        for dir in dwm st slstatus; do
            make -C "$DOTFILES_DIR/$dir" clean install
        done
        ;;
    all)
        link_tree "$HOME_SRC" "$HOME"
        for dir in dwm st slstatus; do
            make -C "$DOTFILES_DIR/$dir" clean install
        done
        ;;
    *)
        printf '%s\n' "usage: $0 [link|build|install|all]" >&2
        exit 1
        ;;
esac
