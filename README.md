# LBYARCH

---

## Car Acceleration Calculator

Computes the acceleration of Y cars from a Y x 3 matrix of single-precision floats
(`Vi` in km/h, `Vf` in km/h, `T` in seconds). The result for each car is an integer in m/s².

- **C (`main.c`)**: collects input, allocates memory, prints output, runs the correctness check, and times the assembly function.
- **x86-64 assembly (`accel.asm`)**: converts km/h to m/s, computes the acceleration, and converts float to int, using scalar SIMD registers (`xmm`) and scalar SIMD floating-point instructions (`movss`, `subss`, `mulss`, `divss`, `cvtss2si`).

Formula: `acceleration = ((Vf - Vi) * 1000 / 3600) / T`, rounded to the nearest integer.

## Files

| File          | Description                                                                 |
| ------------- | --------------------------------------------------------------------------- |
| `main.c`    | C driver program                                                            |
| `accel.asm` | x86-64 assembly function `compute_accel` (Windows x64 calling convention) |
| `input.txt` | Sample input                                                                |

## How to build and run (Windows, NASM + MinGW GCC)

```
nasm -f win64 accel.asm -o accel.obj
gcc -O2 main.c accel.obj -o main.exe
main.exe < input.txt
```

Input format:

```
3
0.0, 62.5, 10.1
60.0, 122.3, 5.5
30.0, 160.7, 7.8
```

Expected output: `2`, `3`, `5`

## Program output and correctness check

The assembly output is compared against a C reference implementation. The program prints `PASS` if every result matches.

![1796204174428](image/README/1796204174428.png)

## Execution time

Only the assembly function `compute_accel` is timed. Each size was run 30 times and the average is reported.
Random input values were used (Vi, Vf: 0.0 to 200.0 km/h, T: 0.1 to 20.0 s).

**Test machine:** `12th Gen Intel(R) Core(TM) i5-12500H`, `16 GB RAM`, `Windows OS`, compiled with `gcc -O2`

| Y (cars) | Avg time (ns) | Avg time (us) | Correct |
| -------- | ------------- | ------------- | ------- |
| 10       | `26.7`      | `0.027`     | PASS    |
| 100      | `100.0`     | `0.100`     | PASS    |
| 1,000    | `790.0`     | `0.790`     | PASS    |
| 10,000   | `7956.7`    | `7.957`     | PASS    |

![1796204194497](image/README/1796204194497.png)

## Performance analysis

<!-- Edit this so it matches YOUR measured numbers. -->

The execution time grows roughly linearly with Y, because the function does a fixed amount of work per car:
three loads, a subtract, a multiply, a divide, a float-to-int conversion, and a store. Going from Y = 10 to Y = 10,000
(1000x more data), the time increased by about `<X>`x.

The most expensive instruction in the loop is `divss`, which has a much higher latency and lower throughput than
`subss` or `mulss`, so it is the main limit on speed. The `1000/3600` conversion factor is computed once before the loop,
so only one division per car remains inside it.

For small inputs (Y = 10), the measured time is very small and is affected by timer resolution and call overhead,
so the time per car looks higher than for large inputs. At Y = 10,000 the matrix (about 120 KB) and output (about 40 KB)
no longer fit in a typical L1 data cache, so memory access can add to the time per car.

The assembly and C reference produced identical results for all tested sizes
