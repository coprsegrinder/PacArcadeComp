# Changelog

Version numbers follow `major.minor.patch`. The exe's version is set in `dist/res/app.rc` and `tools/package.sh`.

## Unreleased
- **Scaling (Graphics options):** SHARP (whole-number sizes, standard) or FILL (as large as the window allows), a menu row again, as in the other Pac-Man ports.
- **Output filter (Esc > SOUND):** OFF (standard), SOFT or WARM, saved as `sound_filter`, as in the other Pac-Man ports.
- **An achievement earned is more than a pop-up (G7):** a short four-note chime (Volume and Mute apply), one pulse on the pad (Vibration) and 1.5 seconds of gold on the light bar (Light bar), as in the other Pac-Man ports.
-- **STATISTICS page:** lifetime totals under ACHIEVEMENTS on the first menu page, the same nine as in the other Pac-Man ports, kept in `statistics.cfg` next to `controls.cfg`. Every game counts (helped or not), the demo does not, Purist mode counts nothing, and RESTORE DEFAULTS keeps them. The per-run summary after a game is unchanged. Tests: tests/test_totals.sh, tests/test_menu.cpp.
 **New Game (G2):** the second row of the main page in every port, labelled NEW GAME; it asks first (NO is chosen), YES restarts. Replaces the Arcade's RESTART GAME row (APPLY - RESTART on the game options stays).
- **Menu standard (the same in all five ports):** the main page reads RESUME, SAVE STATE, LOAD STATE, GAME OPTIONS, GRAPHICS OPTIONS (was DISPLAY), SOUND, CONTROLS, ACHIEVEMENTS, CHEATS, RESTART GAME, RESTORE DEFAULTS, QUIT GAME. VOLUME is MASTER VOLUME, CRT LOOK is CRT FILTER, LIGHTBAR is LIGHT BAR, and FOCUS LOSS PAUSE moved from Controls to the end of GRAPHICS OPTIONS as PAUSE WHEN LEFT. On Controls the order is CHANGE BINDINGS, RESET KEYS, VIBRATION, LIGHT BAR, then the rest.
- **Controls page layout (the same in all five ports):** Esc > CONTROLS opens on a DEVICE row (Left/Right: KEYBOARD or PAD) and lists the bindings of that device (UP, DOWN, LEFT, RIGHT, COIN, START1, START2) at once; CHANGE BINDINGS F9 is directly under the list and opens the bindings screen on the shown device's column (the pad column when PAD is shown and a pad is connected), then RESET KEYS F12 and the rest. The separate BINDINGS / CHANGE KEYS / CHANGE PAD rows are gone; F10 still opens the screen on the pad column. Up and Down skip the list lines.
- **Vibration names:** the vibration levels read OFF / LIGHT / HEAVY, as in the other Pac-Man ports (FULL was renamed HEAVY; an older settings file that says `full` still works).
- **Really quit?:** Esc > QUIT GAME asks first (a question page with NO selected; the window's close button still closes at once).
- **Sharp on scaled screens:** Windows no longer enlarges (and blurs) the picture when its display scaling is above 100 %; the first window is correspondingly smaller there.
- **Window:** the window comes back where it was and at its size, and full screen stays full screen (`fullscreen`, `window_x`, `window_y`, `window_w`, `window_h` in settings.cfg; not with `--purist`, `--shot` or `--measure`; `--scale` wins over the saved size).
- **Sound:** Esc > SOUND has VOLUME (0 to 100 %, standard 100) and MUTE, both saved (`volume`, `mute`; 24 settings). The main page has 12 rows.
- **Controller pulled out:** the game now pauses, as it does when the window loses focus (any key goes on).
- **Restore Defaults, one item, no Vanilla:** the VANILLA switch is gone (an old `vanilla` line in settings.cfg is ignored), and so are the two RESET TO DEFAULTS buttons on the DISPLAY and GAME OPTIONS pages. The first page has one **RESTORE DEFAULTS** item (directly above QUIT GAME) that asks first (NO is selected) and then puts every menu setting back to its standard value, as in the other Pac-Man ports, **without restarting the game** (the game options apply from the next game, or at once at the attract screen). Keys, pad buttons, window size and place, high score, records, achievements and save slots are kept. QUIT GAME asks the same way (a question page, NO first) instead of pressing Enter twice. Tests: tests/test_menu.cpp, tests/test_reset_defaults.sh.

## 2.1.0 (2026-10-28)
- **Frame rate:** Esc > DISPLAY > FRAME RATE offers 30, 60, 75, 100, 120, 144 and UNLOCKED. Display only: the machine still ticks at 60.606 per second whatever is chosen, so the game logic, sound and every replay hash are identical (tests/test_fps_hdr.sh compares the hash logs at 30, 60, 144 and unlocked). Above 60 the sprites are drawn between two ticks (`render_sprites_lerp`, a sprite is shown on its way from where it was one tick ago to where it is now; the picture runs at most one tick, about 16 ms, behind the machine). Smooth pacing (F6) works only at 60. Standard stays 60 and unchanged from 2.0.0. Command line: `--fps 30|60|75|100|120|144|unlocked`. Purist mode is always 60.
- **Removed:** the F3 debug overlay (the layout constants and drawing helpers it shared with the menu stay in `overlay.h/.cpp`); the record messages (the NEW BEST banner, the Records page and menu item, the Records log lines). The records are still kept inside (`records.cfg`) as before, because the achievements use the same level-clear events. `--overlay` is accepted and ignored; an old `overlay` line in settings.cfg is ignored silently.
- settings.cfg: `overlay` replaced by `frame_rate` (21 settings).
- The DISPLAY page has 17 rows (rows are 11 pixels high there).

## 2.0.0 (steps N01 to N55, 2026-10-23)
- **The program no longer contains a Z80 emulator.** Everything below is why that is safe: the game is proved identical to the original, frame for frame.
- The game is now native C++: the original program's routines were rewritten one by one (`src/game/`) and each step was proved identical, frame by frame and cycle by cycle, against the original running on a Z80 emulator. Zero ROM instructions are executed any more (3.1 million frames checked).
- The Z80 emulator is no longer part of the program; it lives in `tests/oracle/` as a test tool. The ROM is read only for data tables (`src/data/`).
- The game state has names: `src/game/state.h` (work RAM) and `src/game/output.h` (screen, sprites, sound registers, latches).
- Documentation rewritten for the native engine (README, ARCHITECTURE, BUILDING, MODDING, src/logic/README.md, MACHINE_NOTES pointers).
- INVINCIBLE has its own CHEATS page in the menu (not in Game Options); a game played with it counts for no records, statistics or achievements.
- The plan (docs/PLAN.md and the plan page) now records the whole project, including the removed steps.
- Fixed: the game could crash when eating a ghost with the INVINCIBLE test option (N49c).

## 1.1.0 (steps T01a to T02k, 2026-10)
- The project is now called PacArcadeComp (program PacArcadeComp.exe; the GitHub repository and the downloads use the same name). Your settings folder %APPDATA%\PacmanPort is unchanged, so your settings, records and high score carry over.
- Readable game rules written and proved identical to the ROM routines (`src/logic/`), and the game can run them: Esc > GAME OPTIONS > RULES > READABLE replaces 24 arcade routines, frame for frame identical to the arcade run (3,000,000-frame proofs). RULES ORIGINAL (the standard) and Purist mode run the untouched arcade program.
- Modding: the `rules.cfg` file (speeds, times, Cruise Elroy and ghost house limits, points, extra-life score), Esc > GAME OPTIONS > WRITE RULES FILE, three example mods in `mods/`, MODDING.md with a worked C++ example. Modded games show MODDED in the window title and never count for the saved high score, records or achievements; Purist mode ignores the file.
- Repository prepared for GitHub: documentation (README, BUILDING, MODDING, ARCHITECTURE, CONTRIBUTING), MIT licence for our own code, third-party licences, `tools/export_github.sh` (clean export with a scan for ROM bytes).
- The Windows zip now also holds the `mods` folder and MODDING.txt. Still no ROM inside.

## 1.0.1 (step S36, release testing)
- First public Windows release of the program: arcade-accurate play of the player's own ROM, menus, save states and rewind, eight save slots, game options (the arcade DIP settings), controls remapping, Xbox / PlayStation 4 / PlayStation 5 pad support with vibration and light bar, statistics, personal bests, achievements, CRT effects (mask, glow, curve, presets), surround and cabinet look, ultrawide screens, Purist mode, first-run ROM finder with friendly messages, REPORT-A-PROBLEM.bat.

## Before 1.0 (summary; details in PROJECT_STATUS.md)
- S01 to S13: study of the arcade machine, ROM identification, disassembly and labelling, memory map, checks against the Pac-Man Dossier.
- S14 to S24: Z80 core, board, video, inputs, first playable build.
- S25 to S30A: sound, replay recorder, behaviour tests, level 256.
- S31 to S34 and X steps: display options, controls, pause/save/rewind, Purist mode, mouse, lightbar, statistics, achievements, CRT effects, cabinet look, ultrawide.
- S35: packaging of the Windows exe.
