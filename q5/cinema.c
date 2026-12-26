/* Q5: seats, waiting list, address calculation, sparse grid */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef struct { int r, c, v; } Triple;   /* element 0 holds rows, cols, count */

/* Task 1 */
static int ins(int *a, int *n, int cap, int pos, int v)
{
    if (*n >= cap || pos < 0 || pos > *n) return -1;
    int s = 0;
    for (int i = *n; i > pos; i--, s++) a[i] = a[i - 1];
    a[pos] = v; (*n)++;
    return s;
}
static int del(int *a, int *n, int pos)
{
    if (pos < 0 || pos >= *n) return -1;
    int s = 0;
    for (int i = pos; i < *n - 1; i++, s++) a[i] = a[i + 1];
    (*n)--;
    return s;
}
static int find(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) if (a[i] == key) return i;
    return -1;
}
static int reverse(int *a, int n)
{
    int swaps = 0;
    for (int i = 0, j = n - 1; i < j; i++, j--, swaps++) { int t = a[i]; a[i] = a[j]; a[j] = t; }
    return swaps;
}
static void show(const char *label, const int *a, int n)
{
    printf("%-28s:", label);
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    putchar('\n');
}
/* Task 3 */
static uintptr_t loc_row(uintptr_t base, long i, long j, long l1, long l2, long u2, size_t w)
{
    return base + (uintptr_t)(((i - l1) * (u2 - l2 + 1) + (j - l2)) * (long)w);
}
static uintptr_t loc_col(uintptr_t base, long i, long j, long l1, long u1, long l2, size_t w)
{
    return base + (uintptr_t)(((j - l2) * (u1 - l1 + 1) + (i - l1)) * (long)w);
}
/* Task 4: fast transpose O(n + t) */
static void transpose(const Triple *a, Triple *b)
{
    int cols = a[0].c, t = a[0].v;
    int *pos = calloc((size_t)cols + 1, sizeof *pos);
    if (!pos) exit(1);
    for (int k = 1; k <= t; k++) pos[a[k].c + 1]++;
    pos[0] = 1;
    for (int c = 1; c <= cols; c++) pos[c] += pos[c - 1];
    b[0] = (Triple){cols, a[0].r, t};
    for (int k = 1; k <= t; k++) b[pos[a[k].c]++] = (Triple){a[k].c, a[k].r, a[k].v};
    free(pos);
}
static void show_triples(const char *title, const Triple *a)
{
    printf("%s\n row col val\n", title);
    for (int k = 0; k <= a[0].v; k++) printf("%4d %3d %3d\n", a[k].r, a[k].c, a[k].v);
}
static void basic(void)
{
    FILE *f = fopen("waiting.txt", "r");
    int w[64], n = 0, x;
    if (!f) exit(1);
    while (n < 60 && fscanf(f, "%d", &x) == 1) w[n++] = x;
    fclose(f);
    show("Waiting list", w, n);
    printf("insert 99 at 2: shifts=%d\n", ins(w, &n, 64, 2, 99)); show("after insert", w, n);
    printf("delete at 0: shifts=%d\n", del(w, &n, 0));             show("after delete", w, n);
    printf("search 99: index %d; search 500: index %d\n", find(w, n, 99), find(w, n, 500));
    printf("reverse: swaps=%d\n", reverse(w, n));                  show("after reverse", w, n);

    int R, C;
    f = fopen("seats.txt", "r");
    if (!f || fscanf(f, "%d %d", &R, &C) != 2) exit(1);
    int *s = malloc((size_t)R * C * sizeof *s);
    if (!s) exit(1);
    for (int i = 0; i < R * C; i++) if (fscanf(f, "%d", &s[i]) != 1) exit(1);
    fclose(f);
    puts("\nSeat matrix (1 = booked) with row totals");
    for (int i = 0; i < R; i++) {
        int t = 0;
        for (int j = 0; j < C; j++) { printf("%2d", s[i * C + j]); t += s[i * C + j]; }
        printf("  | %d\n", t);
    }
    printf("column totals:");
    for (int j = 0; j < C; j++) {
        int t = 0;
        for (int i = 0; i < R; i++) t += s[i * C + j];
        printf(" %d", t);
    }
    puts("\nTranspose");
    for (int j = 0; j < C; j++) {
        for (int i = 0; i < R; i++) printf("%2d", s[i * C + j]);
        putchar('\n');
    }
    free(s);

    Triple a[64], b[64];
    int rows, cols, t = 0, r, c, v;
    f = fopen("grid.txt", "r");
    if (!f || fscanf(f, "%d %d", &rows, &cols) != 2) exit(1);
    while (t < 63 && fscanf(f, "%d %d %d", &r, &c, &v) == 3) a[++t] = (Triple){r, c, v};
    fclose(f);
    a[0] = (Triple){rows, cols, t};
    transpose(a, b);
    show_triples("\nTriplet form", a);
    show_triples("Transpose", b);
    int *full = calloc((size_t)rows * cols, sizeof *full);
    if (!full) exit(1);
    for (int k = 1; k <= t; k++) full[a[k].r * cols + a[k].c] = a[k].v;
    int nz = 0;
    for (int i = 0; i < rows * cols; i++) nz += full[i] != 0;
    printf("Rebuilt full %dx%d matrix: %d non-zeros, cell(%d,%d)=%d\n",
           rows, cols, nz, a[1].r, a[1].c, full[a[1].r * cols + a[1].c]);
    free(full);
}
static void address(void)
{
    static int A[6][8];
    uintptr_t base = (uintptr_t)&A[0][0];
    srand(5);
    puts("| (i, j), lower bounds 1 | computed row-major offset | actual pointer offset | column-major formula |");
    puts("|---|---|---|---|");
    for (int k = 0; k < 10; k++) {
        int i = 1 + rand() % 6, j = 1 + rand() % 8;
        printf("| (%d, %d) | %lu | %td | %lu |\n", i, j,
               (unsigned long)(loc_row(base, i, j, 1, 1, 8, sizeof(int)) - base),
               (char *)&A[i - 1][j - 1] - (char *)A,
               (unsigned long)(loc_col(base, i, j, 1, 6, 1, sizeof(int)) - base));
    }
}
static void shifts(void)
{
    puts("| n | index | insert shifts (formula n-i) | delete shifts (formula n-1-i) |");
    puts("|---|---|---|---|");
    for (int n = 1000; n <= 10000; n *= 10) {
        int idx[3] = {0, n / 2, n};
        for (int k = 0; k < 3; k++) {
            int *a = calloc((size_t)n + 1, sizeof *a), m = n;
            int i = idx[k], di = i == n ? n - 1 : i;
            int s1 = ins(a, &m, n + 1, i, 1);
            m = n;
            int s2 = del(a, &m, di);
            printf("| %d | %d | %d (%d) | %d (%d) |\n", n, i, s1, n - i, s2, n - 1 - di);
            free(a);
        }
    }
}
static void order(void)
{
    enum { M = 4096 };
    int *a = malloc((size_t)M * M * sizeof *a);
    if (!a) exit(1);
    for (long i = 0; i < (long)M * M; i++) a[i] = 1;
    puts("| Traversal | mean of 5 runs (ms) | sum |");
    puts("|---|---|---|");
    for (int col = 0; col < 2; col++) {
        long sum = 0;
        clock_t s = clock();
        for (int r = 0; r < 5; r++) {
            sum = 0;
            for (long x = 0; x < M; x++)
                for (long y = 0; y < M; y++)
                    sum += col ? a[y * M + x] : a[x * M + y];
            __asm__ volatile("" : : "r"(sum) : "memory");
        }
        printf("| %s | %.2f | %ld |\n", col ? "column order" : "row order",
               1e3 * (double)(clock() - s) / CLOCKS_PER_SEC / 5, sum);
    }
    free(a);
}
static void sparse(void)
{
    enum { M = 100 };
    static int full[M][M], tf[M][M];
    static Triple a[M * M + 1], b[M * M + 1];
    int pct[] = {1, 5, 10, 30, 40};
    puts("| non-zeros | full bytes | triplet bytes | full transpose (us) | triplet transpose (us) | smaller form |");
    puts("|---|---|---|---|---|---|");
    for (int p = 0; p < 5; p++) {
        int t = 0;
        for (int i = 0; i < M; i++)
            for (int j = 0; j < M; j++) {
                full[i][j] = (i * M + j) * 37 % 100 < pct[p];
                if (full[i][j]) a[++t] = (Triple){i, j, 1};
            }
        a[0] = (Triple){M, M, t};
        const int reps = 5000;
        clock_t s = clock();
        for (int r = 0; r < reps; r++) {
            for (int i = 0; i < M; i++) for (int j = 0; j < M; j++) tf[j][i] = full[i][j];
            { volatile int sink = tf[r % M][(r * 7) % M]; (void)sink; }
            __asm__ volatile("" : : "r"(tf) : "memory");
            __asm__ volatile("" ::: "memory");
        }
        double f = 1e6 * (double)(clock() - s) / CLOCKS_PER_SEC / reps;
        s = clock();
        for (int r = 0; r < reps; r++) { transpose(a, b); __asm__ volatile("" ::: "memory"); }
        double g = 1e6 * (double)(clock() - s) / CLOCKS_PER_SEC / reps;
        size_t fb = sizeof full, tb = (size_t)(t + 1) * sizeof(Triple);
        printf("| %d%% | %zu | %zu | %.2f | %.2f | %s |\n", pct[p], fb, tb, f, g, tb < fb ? "triplet" : "full");
    }
}
int main(int argc, char **argv)
{
    const char *m = argc > 1 ? argv[1] : "basic";
    if (!strcmp(m, "address")) address();
    else if (!strcmp(m, "shifts")) shifts();
    else if (!strcmp(m, "order")) order();
    else if (!strcmp(m, "sparse")) sparse();
    else basic();
    return 0;
}
