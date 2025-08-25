@echo off
del *.exe
gcc -pthread src/vec.c src/main.c -o run