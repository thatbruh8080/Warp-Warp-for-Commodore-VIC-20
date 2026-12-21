@echo off
cd /d "%~dp0"
cl65 -t vic20 -O -C cartridge.cfg -D PAL --asm-define PAL -o worp-pal.crt -m pal.map display.s main.c || exit /b 1
cl65 -t vic20 -O -C cartridge.cfg -D NTSC --asm-define NTSC -o worp-ntsc.crt -m ntsc.map display.s main.c || exit /b 1
