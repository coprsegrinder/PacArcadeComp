#!/bin/sh
# Lifetime statistics. Part 1: unit test (tests/test_totals.cpp). Part 2: the real program on the S27 replay (hidden screen Xvfb :99): statistics.cfg must agree with the
# game's own --events log, a second run adds to it, Purist writes nothing.
cd "$(dirname "$0")/.." || exit 2
D=build/totals; rm -rf $D; mkdir -p $D/a $D/p
g++ -std=c++17 -O2 -Wall -Wextra tests/test_totals.cpp -o $D/test_totals || { echo "FAIL: build"; exit 1; }
$D/test_totals $D || exit 1
python3 tools/analysis/oracle_replay.py --make $D/s27.replay 7273 >/dev/null || { echo "FAIL: replay"; exit 1; }
sh tools/build_app.sh >/dev/null || { echo "FAIL: build app"; exit 1; }
unset WAYLAND_DISPLAY; export SDL_VIDEODRIVER=x11 DISPLAY=:99; pgrep Xvfb >/dev/null || { Xvfb :99 -screen 0 1280x800x24 >/dev/null 2>&1 & sleep 1; }
run() { n=$1; shift; timeout 250 build/app/pacman-port --no-audio --scale 2 --replay $D/s27.replay --fast --config $D/$n/controls.cfg --no-hiscore --report $D/$n/r.txt "$@" >/dev/null 2>&1; }
fail=0; chk() { if [ "$2" = "$3" ]; then echo "  ok: $1 ($2)"; else echo "  FAIL: $1 (got $2, wanted $3)"; fail=1; fi; }
get() { awk -v k=$2 '$1==k {print $2}' $D/$1/statistics.cfg; }
run a --events $D/a/ev.txt
chk "wafers = DOT events" "$(get a wafers)" "$(grep -c ' DOT$' $D/a/ev.txt)"
chk "power pills = ENERGIZER events" "$(get a power_pills)" "$(grep -c ' ENERGIZER$' $D/a/ev.txt)"
chk "ghosts = GHOST EATEN events" "$(get a ghosts_eaten)" "$(grep -c 'GHOST EATEN' $D/a/ev.txt)"
chk "deaths = DEATH events" "$(get a deaths)" "$(grep -c ' DEATH$' $D/a/ev.txt)"
chk "games = GAME START events" "$(get a games)" "$(grep -c 'GAME START' $D/a/ev.txt)"
cat $D/a/statistics.cfg
W1=$(get a wafers); T1=$(get a play_frames); H1=$(get a high_score)
run a
chk "a second run adds its wafers" "$(get a wafers)" $((W1 * 2))
chk "a second run adds its play time" "$(get a play_frames)" $((T1 * 2))
chk "the high score is not added up" "$(get a high_score)" "$H1"
run p --purist
chk "Purist writes no statistics" "$([ ! -e $D/p/statistics.cfg ] && echo none)" none
[ $fail = 0 ] && echo "RESULT: PASS" || { echo "RESULT: FAIL"; exit 1; }
