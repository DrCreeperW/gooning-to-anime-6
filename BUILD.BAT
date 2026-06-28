@ECHO OFF
IF "%WATCOM%"=="" SET WATCOM=C:\WATCOM
IF NOT EXIST "%WATCOM%\owsetenv.bat" ( ECHO Watcom not found & PAUSE & EXIT /B 1 )
CALL "%WATCOM%\owsetenv.bat" -16
SET INCLUDE=%WATCOM%\H;%WATCOM%\H\WIN
wmake -f GOON6.MAK clean
wmake -f GOON6.MAK
IF EXIST GOON6.EXE ( ECHO Build OK! Copy GOON6.EXE to Win3.1. ) ELSE ( ECHO Build FAILED. )
PAUSE
