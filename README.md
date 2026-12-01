# LBYARCH

## Build and run

---

> #### Windows Powershell

```PowerShell
nasm -f win64 accel.asm -o accel.obj
gcc -O2 main.c accel.obj -o main.exe
Get-Content .\sample_input.txt | .\main.exe
```

Expected output: `2, 3, 5`
