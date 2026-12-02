/*
DADULA, Alliyah Cristine - S30H
PEREZ, Clarise Sofia - S30H
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#define RUNS 30

extern void compute_accel(int n, const float *matrix, int *out);

double now_ns(void)
{
    LARGE_INTEGER freq, c;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1e9 / (double)freq.QuadPart;
}

// C version used only to check the asm output
void c_test(int n, const float *m, int *out)
{
    int i;
    for (i = 0; i < n; i++) {
        float a = (m[i*3+1] - m[i*3]) * (1000.0f / 3600.0f) / m[i*3+2];
        out[i] = (int)lrintf(a);
    }
}

// returns number of rows where the two results differ
int mismatches(int n, const int *a, const int *b)
{
    int bad = 0;
    int i;
    for (i = 0; i < n; i++)
        if (a[i] != b[i]) bad++;
    return bad;
}

int main(void)
{
    // input -> asm -> print -> check
    int n, i, s, r;
    printf("Enter Y (number of cars): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid Y.\n");
        return 1;
    }

    float *m   = malloc(n * 3 * sizeof(float));
    int   *out = malloc(n * sizeof(int));
    int   *ref = malloc(n * sizeof(int));

    printf("Enter %d rows of: Vi, Vf, T\n", n);
    for (i = 0; i < n; i++) {
        if (scanf(" %f , %f , %f", &m[i*3], &m[i*3+1], &m[i*3+2]) != 3) {
            printf("Bad input on row %d.\n", i + 1);
            return 1;
        }
    }

    compute_accel(n, m, out);
    c_test(n, m, ref);

    printf("\nOutput (m/s^2):\n");
    for (i = 0; i < n; i++)
        printf("%d\n", out[i]);

    printf("Correctness check: %s\n",
           mismatches(n, out, ref) == 0 ? "PASS" : "FAIL");

    free(m); free(out); free(ref);

    // performance test
    int sizes[] = {10, 100, 1000, 10000};
    srand(12345);

    printf("\n%-8s %-15s %-15s %s\n", "Y", "avg (ns)", "avg (us)", "correct");
    for (s = 0; s < 4; s++) {
        int Y = sizes[s];
        float *a  = malloc(Y * 3 * sizeof(float));
        int   *o1 = malloc(Y * sizeof(int));
        int   *o2 = malloc(Y * sizeof(int));

        for (i = 0; i < Y; i++) {
            a[i*3]   = (rand() % 2001) / 10.0f;        // Vi: 0.0 - 200.0
            a[i*3+1] = (rand() % 2001) / 10.0f;        // Vf: 0.0 - 200.0
            a[i*3+2] = (rand() % 200 + 1) / 10.0f;     // T : 0.1 - 20.0
        }

        compute_accel(Y, a, o1);

        double total = 0;
        for (r = 0; r < RUNS; r++) {
            double t0 = now_ns();
            compute_accel(Y, a, o1);
            total += now_ns() - t0;
        }
        double avg = total / RUNS;

        c_test(Y, a, o2);
        printf("%-8d %-15.1f %-15.3f %s\n", Y, avg, avg / 1000.0,
               mismatches(Y, o1, o2) == 0 ? "PASS" : "FAIL");

        free(a); free(o1); free(o2);
    }
    return 0;
}