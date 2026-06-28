# GOON6.MAK - Open Watcom Win16 Makefile
CC = wcc
LINK = wlink
RC = wrc

# Max size optimization, merge segments where possible
CFLAGS = -bt=windows -dWIN16 -ml -W3 -zq -oas -s -ox -ei -DWINVER=0x030a -I$(%WATCOM)\h -I$(%WATCOM)\h\win
LFLAGS = system windows op map option eliminate option quiet

OBJS = GOON6.obj MENU.obj SOUND.obj

GOON6.EXE: $(OBJS) GOON6.res GOON6.DEF
	$(LINK) $(LFLAGS) name GOON6.EXE file {$(OBJS)} library user, gdi, kernel
	$(RC) -q GOON6.res GOON6.EXE

GOON6.obj: WINMAIN.C RENDER.C GAME.C MAPS.C
	$(CC) $(CFLAGS) WINMAIN.C RENDER.C GAME.C MAPS.C

MENU.obj: MENU.C
	$(CC) $(CFLAGS) MENU.C

SOUND.obj: SOUND.C
	$(CC) $(CFLAGS) SOUND.C

GOON6.res: GOON6.RC GOON6.H
	$(RC) -bt=windows -r -I$(%WATCOM)\h -I$(%WATCOM)\h\win GOON6.RC

clean: .SYMBOLIC
	-del *.obj
	-del *.res
	-del *.exe
	-del *.map
