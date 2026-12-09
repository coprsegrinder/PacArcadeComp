#!/bin/sh
# VANILLA: with it on, saved non-standard game settings, a rules mod, save states and cheats have no effect on the game; off, they work as before.
#  1. vanilla on  + 5 lives, hard, readable rules, rules.cfg: standard DIP switches, original rules, save / load refused, no save file
#  2. the same files with vanilla off (the control): the mod is in use and saving writes a file
#  3. switched off in the menu: the game restarts with the player's own DIP switches
#  4. switched on in the menu: the game restarts with the standard DIP switches and the choice is saved
# Needs roms/pacman.zip, g++, SDL2 and Xvfb: it always draws on the invisible display :99, never on the desktop. Under a minute.
cd "$(dirname "$0")/.." || exit 2
sh tools/build_app.sh >/dev/null || { echo "FAIL: build"; exit 1; }
unset WAYLAND_DISPLAY; export DISPLAY=:99; pgrep -f "Xvfb :99" >/dev/null || { Xvfb :99 -screen 0 1280x800x24 >/dev/null 2>&1 & sleep 1; }
T=build/vanilla; rm -rf $T; mkdir -p $T
fail=0
chk() { if [ "$2" = "$3" ]; then echo "  ok: $1"; else echo "  FAIL: $1 (got \"$2\", wanted \"$3\")"; fail=1; fi; }
setup() { mkdir -p $T/$1; printf 'vanilla %s\nlives 5\ndifficulty hard\nrules readable\n' "$2" > $T/$1/settings.cfg; cp mods/double_points.cfg $T/$1/rules.cfg; }
run() { d=$1; shift; timeout 300 build/app/pacman-port --fast --no-audio --ticks 900 --config $T/$d/controls.cfg "$@" > $T/$d/out.txt 2>&1 || { echo "FAIL: run $d"; tail -5 $T/$d/out.txt; fail=1; }; }
has() { grep -q -- "$2" $T/$1/out.txt && echo yes || echo no; }
saves() { find $T/$1 -type f ! -name settings.cfg ! -name rules.cfg ! -name out.txt ! -name controls.cfg ! -name highscore.txt ! -name achievements.cfg | wc -l | tr -d ' '; }
dip() { sed -n "s/.*restarted ($2), DIP switches now \([0-9A-F]*\).*/\1/p" $T/$1/out.txt; }

setup a on;  run a --cmd-at 200:savestate,400:loadstate
chk "1. the log says Vanilla is on" "$(has a 'Vanilla: ON')" yes
chk "1. the original rules run" "$(has a 'Game rules: original ROM routines')" yes
chk "1. the settings count as standard" "$(has a 'a game setting is not at its standard value')" no
chk "1. save and load (F2 / F4) are refused" "$(grep -c 'switched off while Vanilla is on' $T/a/out.txt)" 2
chk "1. no save file is written" "$(saves a)" 0
chk "1. the saved choices are kept" "$(grep -c '^lives 5' $T/a/settings.cfg)" 1

setup b off; run b --cmd-at 200:savestate
chk "2. control: the rules file is in use" "$(has b 'READABLE with a rules file')" yes
chk "2. control: save writes a file" "$([ "$(saves b)" -ge 1 ] && echo yes || echo no)" yes

setup c on;  run c --cmd-at 100:vanilla,110:vanilla
chk "3. switched off: restart with the player's DIP switches" "$([ -n "$(dip c 'vanilla off')" ] && [ "$(dip c 'vanilla off')" != C9 ] && echo yes || echo no)" yes
chk "3. the choice is saved" "$(grep -c '^vanilla off' $T/c/settings.cfg)" 1

setup d off; run d --cmd-at 100:vanilla,110:vanilla
chk "4. switched on: restart with the standard DIP switches" "$(dip d 'vanilla on')" C9
chk "4. the choice is saved" "$(grep -c '^vanilla on' $T/d/settings.cfg)" 1

[ $fail = 0 ] && echo "PASS test_vanilla.sh" || { echo "FAIL test_vanilla.sh"; exit 1; }
