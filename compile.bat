@echo off
echo Compilation de SchedSim...
gcc -g -std=c99 -Wall -Wextra -o bin/schedsim.exe main.c module_data.c module_database.c module_simulation.c
if %errorlevel% equ 0 (
    echo Compilation reussie!
    echo.
    echo Pour executer: bin\schedsim.exe
    echo Pour executer avec 5 taches: bin\schedsim.exe 5
) else (
    echo Erreur de compilation!
    pause
)