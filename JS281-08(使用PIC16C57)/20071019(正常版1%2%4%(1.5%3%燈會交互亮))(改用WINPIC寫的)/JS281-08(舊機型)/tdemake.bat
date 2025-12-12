@echo off
set PATH=e:\winpic
MPASM.EXE  w.asm /aINHX8M /q > tde.err
if ERRORLEVEL 1 goto ERROR
goto done
:error
if exist tde.err type tde.err >>w.err
echo (last command = %CMDLINE%) >>w.err
echo ERRORS! >>w.err
:done
@cls
