@echo off
nasm -f win64 accel.asm -o accel.obj
gcc -O2 -ffp-contract=off main.c accel.obj -o main.exe
main.exe < sample_input.txt > output.txt