#!/bin/sh
# NEW GAME (second row of the main page, asks first): in the real program on the hidden screen (Xvfb :99). Esc, Down, Enter (the question, on NO), Down, Enter (YES): the machine starts again and the power-on
# tests are run without being shown, so that the picture is at the attract screen at once (the report says how many frames were skipped, and the log has no line for a restart before YES).
cd "$(dirname "$0")/.." || exit 2
D=build/newgame; rm -rf $D; mkdir -p $D
sh tools/build_app.sh >/dev/null || { echo "FAIL: build"; exit 1; }
unset WAYLAND_DISPLAY; export SDL_VIDEODRIVER=x11 DISPLAY=:99; pgrep Xvfb >/dev/null || { Xvfb :99 -screen 0 1280x800x24 >/dev/null 2>&1 & sleep 1; }
fail=0; chk() { if [ "$2" = "$3" ]; then echo "  ok: $1 ($2)"; else echo "  FAIL: $1 (got \"$2\", wanted \"$3\")"; fail=1; fi; }
printf '# t\nhigh_score = 5000\n' > $D/hs.txt
build/app/pacman-port --no-audio --scale 2 --config $D/a.cfg --report $D/a.txt --hiscore $D/hs.txt --ticks 10000000 >/dev/null 2>&1 &
P=$!; sleep 4; W=$(xdotool search --name "PacArcadeComp" | head -1)
k() { xdotool key --window $W $1; sleep 0.6; }
k Escape; k Down; k Return
k Down; k Return; sleep 1
kill $P 2>/dev/null; wait $P 2>/dev/null
chk "the game restarted from the menu" "$(grep -c 'Game: restarted (from the menu' $D/a.txt)" 1
N=$(grep -o 'power-on frames skipped' $D/a.txt | head -1); chk "the power-on frames were skipped" "$N" "power-on frames skipped"
F=$(grep -o '[0-9]* power-on frames skipped' $D/a.txt | head -1 | cut -d' ' -f1); echo "  frames skipped: $F"
chk "the attract screen was reached (not the 2400-frame limit)" "$([ "${F:-9999}" -lt 2400 ] && [ "${F:-0}" -gt 0 ] && echo yes)" yes
[ $fail = 0 ] && echo "RESULT: PASS" || { echo "RESULT: FAIL"; exit 1; }
