/* Q6: recursion. Usage: ./rec mode [n] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef unsigned long long u64;
static long long calls, moves;
static int quiet;

/* returns 0 on overflow (n > 20) or negative n */
static u64 fact(int n)
{
    if (n < 0 || n > 20) return 0;
    if (n <= 1) return 1;
    return (u64)n * fact(n - 1);
}
static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
static double power(double x, int n)
{
    if (n < 0) return 1.0 / power(x, -n);
    if (n == 0) return 1.0;
    double h = power(x, n / 2);
    return n % 2 ? h * h * x : h * h;
}
static int bsearch_rec(const int *a, int lo, int hi, int key)
{
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    return a[mid] < key ? bsearch_rec(a, mid + 1, hi, key) : bsearch_rec(a, lo, mid - 1, key);
}
static u64 fib_plain(int n) { calls++; return n < 2 ? (u64)n : fib_plain(n - 1) + fib_plain(n - 2); }
static u64 memo[100];
static u64 fib_memo(int n)
{
    calls++;
    if (n < 2) return (u64)n;
    if (memo[n]) return memo[n];
    return memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
}
static u64 fib_iter(int n)
{
    u64 a = 0, b = 1;
    for (int i = 0; i < n; i++) { u64 t = a + b; a = b; b = t; calls++; }
    return a;
}
static void hanoi(int n, char from, char to, char via)
{
    if (n == 0) return;
    hanoi(n - 1, from, via, to);
    moves++;
    if (!quiet) printf("move disk %d: %c -> %c\n", n, from, to);
    hanoi(n - 1, via, to, from);
}
/* Task 4 */
static u64 fact_tail(int n, u64 acc) { return n <= 1 ? acc : fact_tail(n - 1, acc * (u64)n); }
static u64 fact_loop(int n) { u64 acc = 1; while (n > 1) acc *= (u64)n--; return acc; }

static long long sum_rec(long long n) { return n == 0 ? 0 : n + sum_rec(n - 1); }
static long long sum_tail(long long n, long long acc) { return n == 0 ? acc : sum_tail(n - 1, acc + n); }

static double time_fib(u64 (*f)(int), int n, long long *c)
{
    long reps = 0;
    clock_t s = clock();
    volatile u64 sink;
    do { memset(memo, 0, sizeof memo); calls = 0; volatile int m = n; sink = f(m); reps++; }
    while (clock() - s < CLOCKS_PER_SEC / 10);
    (void)sink; *c = calls;
    return 1e3 * (double)(clock() - s) / CLOCKS_PER_SEC / (double)reps;
}
static void demo(void)
{
    int a[] = {3, 8, 15, 21, 42, 57, 90};
    printf("fact(5)=%llu  gcd(48,18)=%d  power(2,10)=%.0f  binary search 42 -> index %d\n",
           fact(5), gcd(48, 18), power(2, 10), bsearch_rec(a, 0, 6, 42));
    calls = 0; u64 p = fib_plain(10); printf("fib_plain(10)=%llu calls=%lld\n", p, calls);
    calls = 0; u64 v = fib_memo(10); printf("fib_memo(10)=%llu calls=%lld\n", v, calls);
    calls = 0; v = fib_iter(10); printf("fib_iter(10)=%llu steps=%lld\n", v, calls);
    printf("fact_tail(10,1)=%llu  fact_loop(10)=%llu\n", fact_tail(10, 1), fact_loop(10));
}
static void tests(void)
{
    int a[] = {3, 8, 15};
    printf("fact(0)=%llu\nfact(1)=%llu\nfact(20)=%llu\n", fact(0), fact(1), fact(20));
    printf("fact(21)=%llu (0 = overflow reported)\n", fact(21));
    printf("gcd(0,0)=%d\ngcd(0,5)=%d\n", gcd(0, 0), gcd(0, 5));
    printf("power(2,0)=%g\npower(2,-3)=%g\n", power(2, 0), power(2, -3));
    printf("absent key 9 -> %d\nempty array -> %d\n", bsearch_rec(a, 0, 2, 9), bsearch_rec(a, 0, -1, 9));
}
int main(int argc, char **argv)
{
    const char *m = argc > 1 ? argv[1] : "demo";
    long long n = argc > 2 ? atoll(argv[2]) : 3;
    if (!strcmp(m, "tests")) tests();
    else if (!strcmp(m, "hanoi")) { hanoi((int)n, 'A', 'C', 'B'); printf("moves=%lld\n", moves); }
    else if (!strcmp(m, "hanoitab")) {
        quiet = 1;
        puts("| n | moves | 2^n - 1 | match |"); puts("|---|---|---|---|");
        for (int d = 1; d <= 20; d++) {
            moves = 0; hanoi(d, 'A', 'C', 'B');
            printf("| %d | %lld | %lld | %s |\n", d, moves, (1LL << d) - 1, moves == (1LL << d) - 1 ? "yes" : "no");
        }
        moves = 0; clock_t s = clock(); hanoi(25, 'A', 'C', 'B');
        printf("\nn = 25: %lld moves in %.1f ms\n", moves, 1e3 * (double)(clock() - s) / CLOCKS_PER_SEC);
    } else if (!strcmp(m, "fib")) {
        int ns[] = {10, 20, 30, 35};
        puts("| n | plain calls | plain ms | memo calls | memo ms | iter steps | iter ms |");
        puts("|---|---|---|---|---|---|---|");
        for (int k = 0; k < 4; k++) {
            long long c1, c2, c3;
            double a = time_fib(fib_plain, ns[k], &c1), b = time_fib(fib_memo, ns[k], &c2), c = time_fib(fib_iter, ns[k], &c3);
            printf("| %d | %lld | %.5f | %lld | %.6f | %lld | %.6f |\n", ns[k], c1, a, c2, b, c3, c);
        }
    } else if (!strcmp(m, "sum")) printf("%lld\n", sum_rec(n));
    else if (!strcmp(m, "tail")) printf("%lld\n", sum_tail(n, 0));
    else demo();
    return 0;
}
