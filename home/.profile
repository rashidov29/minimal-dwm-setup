export LANG=en_US.UTF-8
export PATH="$HOME/.local/bin:/bin:/usr/bin:/sbin:/usr/sbin"

export PS1='\u:\w\$ '

if [ "$PS1" ]; then
  case $TERM in
    xterm*|rxvt*)
      PROMPT_COMMAND='echo -ne "\033]0;${USER}@${HOSTNAME}: ${PWD}\007"'
      ;;
  esac
fi

export KISS_PATH=$HOME/kiss-recipes:/var/db/kiss/repo/core:/var/db/kiss/repo/extra:/var/db/kiss/repo/wayland:/var/db/kiss/community/community

export ENV=$HOME/.mkshrc
export TZ="TRT-3"
export MALLOC_ARENA_MAX=2
alias firefox='/bin/apulse /bin/firefox'

export PATH="$PATH:$HOME/samsung-a33-flash/tools:$HOME/samsung-a33-flash/tools/platform-tools"

alias ra3='(cd "$HOME/.wine/drive_c/Games/Command and Conquer Red Alert 3 Complete/Command and Conquer Red Alert 3" && WINEPREFIX="$HOME/.wine" WINEDLLOVERRIDES="d3d9=n,b" DXVK_HUD=1 DXVK_LOG_LEVEL=info wine RA3.exe)'
