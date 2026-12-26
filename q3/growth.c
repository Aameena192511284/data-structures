/* Task 11: doubling against fixed +10 growth */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static void run(int doubling, int n)
{
    int reps = 50;
    long calls = 0; long long copied = 0;
    clock_t a = clock();
    for (int r = 0; r < reps; r++) {
        size_t cap = 4, top = 0; int *d = malloc(cap * sizeof *d);
        calls = 0; copied = 0;
        for (int i = 0; i < n; i++) {
            if (top == cap) {
                cap = doubling ? cap * 2 : cap + 10;
                int *p = realloc(d, cap * sizeof *p);
                if (!p) exit(1);
                d = p; calls++; copied += (long long)top;
            }
            d[top++] = i;
        }
        volatile int sink = d[top - 1]; (void)sink;
        free(d);
    }
    printf("| %s | %ld | %lld | %.3f |\n", doubling ? "doubling" : "+10", calls, copied,
           1e3 * (double)(clock() - a) / CLOCKS_PER_SEC / reps);
}
int main(void)
{
    puts("| Growth | realloc calls | elements copied | time (ms) |");
    puts("|---|---|---|---|");
    run(1, 100000); run(0, 100000);
    return 0;
}
