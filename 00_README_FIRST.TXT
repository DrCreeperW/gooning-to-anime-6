GOONING TO ANIME 6 v1.1
========================
Win16 First-Person Shooter for Windows 3.1

THIS IS THE SOURCE RELEASE - BUILD IT YOURSELF
------------------------------------------------

This ZIP contains complete C source + all audio.
It does NOT contain GOON6.EXE - build it, it's free!

HOW TO BUILD (Open Watcom - FREE):
----------------------------------
1. Download Open Watcom V2
   https://github.com/open-watcom/open-watcom-v2/releases
   Install to C:\WATCOM

2. Start Menu -> "Open Watcom Build Environment"
   (a black cmd window with "Open Watcom Build Environment" banner)
   THAT IS CORRECT - you are ready to compile.

3. cd to this GOON6 folder, e.g.:
   cd /d C:\Users\You\Downloads\GOON6

4. wmake -f GOON6.MAK

5. Done! GOON6.EXE ~190KB is created.

If wmake says "not recognized":
   C:\WATCOM\owsetenv.bat
   wmake -f GOON6.MAK

TROUBLESHOOTING:
 - "winnt.h / eax register" errors?
   Fixed in v1.1b - update your source.
   Make sure you're using -bt=windows in GOON6.MAK
   (this is already set correctly)

 - "POINT c = { ... }" errors?
   Fixed in v1.1b

HOW TO RUN:
-----------
GOON6.EXE is a 16-bit Windows 3.1 app.
It will NOT run by double-clicking on 64-bit Windows.

Use DOSBox-X + Windows 3.1:
 1. Install DOSBox-X - https://dosbox-x.com/
 2. Install Windows 3.1 inside DOSBox-X
 3. Copy the compiled GOON6 folder in
 4. In Windows 3.1: File -> Run -> C:\GOON6\GOON6.EXE
 5. Play!

INSTALL.BAT is NOT the compiler!
INSTALL.BAT just copies .MID/.WAV files around AFTER
you already built GOON6.EXE. Ignore it until you have an EXE.

CONTROLS:
 WASD / Arrows move, Mouse turn
 SPACE shoot, 1/2 Pistol/Shotgun, E use doors

Enjoy! - GoonSoft 1996
THANK YOU FOR PLAYING
GOONING TO ANIME 7 - COMING SOMEDAY - MAYBE
