#!/bin/sh
# FRAME COUNTER (P11): the setting is read from the settings file, the readout "N PICTURES A SECOND" is drawn at the top left of the picture, off by default, and it does not change the game
# (the hash log of the attract screen is equal with it on; replay runs do not read the settings file). Hidden screen (Xvfb :99).
cd "$(dirname "$0")/.." || exit 2
D=build/fcounter; rm -rf $D; mkdir -p $D
sh tools/build_app.sh >/dev/null || { echo "FAIL: build"; exit 1; }
unset WAYLAND_DISPLAY; export SDL_VIDEODRIVER=x11 DISPLAY=:99; pgrep Xvfb >/dev/null || { Xvfb :99 -screen 0 1280x800x24 >/dev/null 2>&1 & sleep 1; }
fail=0; chk() { if [ "$2" = "$3" ]; then echo "  ok: $1"; else echo "  FAIL: $1 (got \"$2\", wanted \"$3\")"; fail=1; fi; }
mkdir -p $D/on $D/off; printf 'frame_counter on\n' > $D/on/settings.cfg; printf 'frame_counter off\n' > $D/off/settings.cfg
A="build/app/pacman-port --no-audio --no-hiscore --ticks 900 --scale 3"
timeout 90 $A --config $D/on/c.cfg --shot $D/on.png >/dev/null 2>&1
timeout 90 $A --config $D/off/c.cfg --shot $D/off.png >/dev/null 2>&1
chk "the two shots exist" "$(test -s $D/on.png && test -s $D/off.png && echo yes)" yes
chk "the counter changes the picture (on differs from off)" "$(cmp -s $D/on.png $D/off.png && echo same || echo different)" different
H="build/app/pacman-port --fast --no-hiscore --ticks 2000"
$H --config $D/on/c.cfg --hashlog $D/h_on.log >/dev/null 2>&1; $H --config $D/off/c.cfg --hashlog $D/h_off.log >/dev/null 2>&1
chk "hash log has lines" "$([ "$(wc -l < $D/h_off.log)" -ge 2000 ] && echo yes)" yes
chk "the game is the same with the counter on" "$(cmp -s $D/h_on.log $D/h_off.log && echo same || echo different)" same
[ $fail = 0 ] && echo "RESULT: PASS" || { echo "RESULT: FAIL"; exit 1; }
