"""docs/disasm/pacman.asm is made from the player's own ROM, so it is not in the repository: make it when a test needs it.
Needs roms/pacman.zip, z80dasm and z80asm (apt-get install z80dasm z80asm). Run from the project folder."""
import os, subprocess, sys

def ensure():
    if os.path.exists('docs/disasm/pacman.asm'): return
    if not os.path.exists('build/rom/prog.bin'):
        subprocess.run([sys.executable, 'tools/check_rom.py'], check=True, stdout=subprocess.DEVNULL)
    report = 'docs/evidence/S08_roundtrip.txt'   # trace_disasm dates its report: keep the committed one
    kept = open(report, 'rb').read() if os.path.exists(report) else None
    subprocess.run([sys.executable, 'tools/trace_disasm.py'], check=True, stdout=subprocess.DEVNULL)
    if kept is not None: open(report, 'wb').write(kept)
