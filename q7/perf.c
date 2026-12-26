/* Q7: search and sort measurement. Usage: ./perf frags|counts|sortt|ratio|compare|space */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define BARRIER() __asm__ volatile("" ::: "memory")
static long long cmp;               /* global comparison counter */
static int depth, maxdepth;

static int linear(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) { cmp++; if (a[i] == key) return i; }
    return -1;
}
/* one three-way comparison counted per probe */
static int binary(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        cmp++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
static int binary_rec(const int *a, int lo, int hi, int key)
{
    if (++depth > maxdepth) maxdepth = depth;
    int r = -1;
    if (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) r = mid;
        else r = a[mid] < key ? binary_rec(a, mid + 1, hi, key) : binary_rec(a, lo, mid - 1, key);
    }
    depth--;
    return r;
}
static void insertion(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int k = a[i], j = i - 1;
        while (j >= 0) { cmp++; if (a[j] <= k) break; a[j + 1] = a[j]; j--; }
        a[j + 1] = k;
    }
}
static void selection(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) { cmp++; if (a[j] < a[m]) m = j; }
        int t = a[i]; a[i] = a[m]; a[m] = t;
    }
}
/* order: 0 sorted, 1 reverse, 2 random; values are 2,4,...,2n */
static void fill(int *a, int n, int order)
{
    for (int i = 0; i < n; i++) a[i] = 2 * (order == 1 ? n - i : i + 1);
    if (order == 2)
        for (int i = n - 1; i > 0; i--) { int j = rand() % (i + 1), t = a[i]; a[i] = a[j]; a[j] = t; }
}
static int *arr(int n) { int *p = malloc((size_t)n * sizeof *p); if (!p) exit(1); return p; }

static void frags(void)
{
    puts("| n | (a) single loop | (b) nested n x n | (c) i *= 2 | (d) inner to i |");
    puts("|---|---|---|---|---|");
    for (int n = 10; n <= 1000; n *= 10) {
        long long a = 0, b = 0, c = 0, d = 0;
        for (int i = 0; i < n; i++) a++;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) b++;
        for (int i = 1; i < n; i *= 2) c++;
        for (int i = 1; i <= n; i++) for (int j = 1; j <= i; j++) d++;
        printf("| %d | %lld | %lld | %lld | %lld |\n", n, a, b, c, d);
    }
}
static double harmonic(int n) { double h = 0; for (int i = 1; i <= n; i++) h += 1.0 / i; return h; }
static void counts(void)
{
    puts("| n | algorithm | best (measured / theory) | average (measured / theory) | worst (measured / theory) |");
    puts("|---|---|---|---|---|");
    for (int n = 10; n <= 10000; n *= 10) {
        int *a = arr(n);
        long long best, worst; double avg;
        int lg = 0; while ((1 << lg) <= n) lg++;          /* floor(log2 n)+1 */
        fill(a, n, 0);
        cmp = 0; linear(a, n, a[0]); best = cmp;
        cmp = 0; linear(a, n, a[n - 1]); worst = cmp;
        cmp = 0; for (int i = 0; i < n; i++) linear(a, n, a[i]); avg = (double)cmp / n;
        printf("| %d | linear | %lld / 1 | %.1f / %.1f | %lld / %d |\n", n, best, avg, (n + 1) / 2.0, worst, n);
        cmp = 0; binary(a, n, a[(n - 1) / 2]); best = cmp;
        cmp = 0; binary(a, n, 2 * n + 1); worst = cmp;
        cmp = 0; for (int i = 0; i < n; i++) binary(a, n, a[i]); avg = (double)cmp / n;
        printf("| %d | binary | %lld / 1 | %.2f / ~%d | %lld / %d |\n", n, best, avg, lg - 1, worst, lg);
        for (int sel = 0; sel < 2; sel++) {
            void (*f)(int *, int) = sel ? selection : insertion;
            long long half = (long long)n * (n - 1) / 2, av = 0;
            fill(a, n, 0); cmp = 0; f(a, n); best = cmp;
            fill(a, n, 1); cmp = 0; f(a, n); worst = cmp;
            for (int r = 0; r < 5; r++) { fill(a, n, 2); cmp = 0; f(a, n); av += cmp; }
            printf("| %d | %s | %lld / %lld | %.0f / %.0f | %lld / %lld |\n", n, sel ? "selection" : "insertion",
                   best, sel ? half : (long long)n - 1, av / 5.0, sel ? (double)half : n * (n - 1) / 4.0 + n - harmonic(n), worst, half);
        }
        free(a);
    }
}
static double sort_ms(void (*f)(int *, int), int n)
{
    int *src = arr(n), *w = arr(n);
    double tot = 0;
    for (int r = 0; r < 5; r++) {
        fill(src, n, 2); memcpy(w, src, (size_t)n * sizeof *w);
        clock_t s = clock(); f(w, n); tot += (double)(clock() - s);
        BARRIER();
    }
    free(src); free(w);
    return 1e3 * tot / CLOCKS_PER_SEC / 5;
}
static void sortt(void)
{
    puts("| n | insertion sort (ms) | selection sort (ms) |");
    puts("|---|---|---|");
    for (int n = 5000; n <= 40000; n *= 2)
        printf("| %d | %.2f | %.2f |\n", n, sort_ms(insertion, n), sort_ms(selection, n));
}
/* repeat for at least 0.1 s, return time per operation in ns */
static double search_ns(int kind, int n)
{
    int *a = arr(n);
    fill(a, n, 0);
    long reps = 0; volatile int sink = 0;
    clock_t s = clock();
    do {
        for (int i = 0; i < 100; i++) {
            sink += kind ? binary(a, n, 2 * n + 1) : linear(a, n, -1);
            BARRIER();
        }
        reps += 100;
    } while (clock() - s < CLOCKS_PER_SEC / 10);
    double t = 1e9 * (double)(clock() - s) / CLOCKS_PER_SEC / (double)reps;
    free(a);
    return t;
}
static void ratio(void)
{
    puts("| algorithm | n | T(n) | T(2n) | ratio | expected |");
    puts("|---|---|---|---|---|---|");
    for (int k = 0; k < 2; k++)
        for (int n = 100000; n <= 400000; n *= 2) {
            double x = search_ns(k, n), y = search_ns(k, 2 * n);
            printf("| %s search | %d | %.1f ns | %.1f ns | %.2f | %s |\n", k ? "binary" : "linear", n, x, y, y / x, k ? "about 1" : "2");
        }
    for (int n = 10000; n <= 20000; n *= 2) {
        double x = sort_ms(insertion, n), y = sort_ms(insertion, 2 * n);
        printf("| insertion sort | %d | %.1f ms | %.1f ms | %.2f | 4 |\n", n, x, y, y / x);
    }
}
static int by_int(const void *x, const void *y)
{
    int a = *(const int *)x, b = *(const int *)y;
    return (a > b) - (a < b);
}
static void compare(void)
{
    enum { NR = 50000, Q = 20000 };
    int *src = arr(NR), *w = arr(NR), *keys = arr(Q);
    srand(42); fill(src, NR, 2);
    for (int i = 0; i < Q; i++) keys[i] = src[rand() % NR];
    puts("| method | preparation (ms) | 20,000 look-ups (ms) | total (ms) | found |");
    puts("|---|---|---|---|---|");
    const char *nm[] = {"(a) linear search", "(b) insertion sort + binary", "(c) qsort + binary"};
    for (int m = 0; m < 3; m++) {
        memcpy(w, src, NR * sizeof *w);
        clock_t s = clock();
        if (m == 1) insertion(w, NR);
        if (m == 2) qsort(w, NR, sizeof *w, by_int);
        clock_t p = clock();
        int found = 0;
        for (int i = 0; i < Q; i++) found += (m ? binary(w, NR, keys[i]) : linear(w, NR, keys[i])) >= 0;
        clock_t e = clock();
        double k = 1e3 / CLOCKS_PER_SEC;
        printf("| %s | %.2f | %.2f | %.2f | %d |\n", nm[m], (p - s) * k, (e - p) * k, (e - s) * k, found);
    }
    free(src); free(w); free(keys);
}
static void space(void)
{
    puts("| n | linear | binary (loop) | insertion | selection | recursive binary max depth |");
    puts("|---|---|---|---|---|---|");
    for (int n = 10; n <= 1000000; n *= 10) {
        int *a = arr(n); fill(a, n, 0);
        depth = maxdepth = 0; binary_rec(a, 0, n - 1, 2 * n + 1);
        /* auxiliary bytes = scalar locals only */
        printf("| %d | %zu B | %zu B | %zu B | %zu B | %d |\n", n, sizeof(int), 3 * sizeof(int), 3 * sizeof(int), 4 * sizeof(int), maxdepth);
        free(a);
    }
}
int main(int argc, char **argv)
{
    const char *m = argc > 1 ? argv[1] : "counts";
    srand(1);
    if (!strcmp(m, "frags")) frags();
    else if (!strcmp(m, "sortt")) sortt();
    else if (!strcmp(m, "ratio")) ratio();
    else if (!strcmp(m, "compare")) compare();
    else if (!strcmp(m, "space")) space();
    else counts();
    return 0;
}
