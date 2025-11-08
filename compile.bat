@echo off
echo Compiling Railway Reservation System...
echo.

gcc -o railway_system main.c menu.c gui.c train.c reservation.c utils.c

if %errorlevel% equ 0 (
    echo.
    echo Compilation successful!
    echo Running the program...
    echo.
    railway_system.exe
) else (
    echo.
    echo Compilation failed!
    pause
)