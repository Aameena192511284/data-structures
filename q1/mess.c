/* Q1: Hostel mess billing. Usage: ./mess file [list|time|sizes] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <time.h>
#define MAXID 1000   /* valid ids: 1..999 */
#define BARRIER() __asm__ volatile("" ::: "memory")

struct MealRecord { int id; char name[30]; char meal; int qty; double rate; };

static struct MealRecord *recs;
static size_t n, cap, rejected;
static double total[MAXID];
static char seen[MAXID];

/* insert, search and delete (Task 8) */
static int insert_rec(struct MealRecord r)
{
    if (n == cap) {
        size_t nc = cap ? cap * 2 : 16;
        struct MealRecord *p = realloc(recs, nc * sizeof *p);
        if (!p) return 0;
        recs = p; cap = nc;
    }
    recs[n++] = r;
    return 1;
}
static long search_rec(int id)
{
    for (size_t i = 0; i < n; i++) if (recs[i].id == id) return (long)i;
    return -1;
}
static int delete_rec(size_t pos)
{
    if (pos >= n) return 0;
    memmove(&recs[pos], &recs[pos + 1], (n - pos - 1) * sizeof recs[0]);
    n--;
    return 1;
}

/* Task 1: read and validate */
static int read_file(const char *fn)
{
    FILE *fp = fopen(fn, "r");
    char line[256], name[128], extra[2];
    int lineno = 0;
    if (!fp) { perror(fn); return 0; }
    while (fgets(line, sizeof line, fp)) {
        struct MealRecord r;
        const char *why = NULL;
        lineno++;
        int k = sscanf(line, "%d %127s %c %d %lf %1s",
                       &r.id, name, &r.meal, &r.qty, &r.rate, extra);
        if (k != 5) why = "missing or extra field";
        else if (r.id <= 0 || r.id >= MAXID) why = "invalid id";
        else if (strlen(name) >= sizeof r.name) why = "name longer than 29 characters";
        else if (!strchr("BLD", r.meal)) why = "meal type is not B, L or D";
        else if (r.qty < 0) why = "negative quantity";
        else if (r.rate < 0) why = "negative rate";
        if (why) { printf("Line %d rejected: %s\n", lineno, why); rejected++; continue; }
        strcpy(r.name, name);
        if (!insert_rec(r)) { fputs("out of memory\n", stderr); break; }
    }
    fclose(fp);
    return 1;
}

/* Task 2: data, then information */
static void print_raw(void)
{
    printf("%-6s %-12s %-4s %4s %8s\n", "ID", "Name", "Meal", "Qty", "Rate");
    for (size_t i = 0; i < n; i++)
        printf("%-6d %-12s %-4c %4d %8.2f\n", recs[i].id, recs[i].name,
               recs[i].meal, recs[i].qty, recs[i].rate);
}
__attribute__((noinline)) static int bill_aos(const struct MealRecord *a, size_t m)
{
    int best = -1;
    memset(total, 0, sizeof total); memset(seen, 0, sizeof seen);
    for (size_t i = 0; i < m; i++) {
        total[a[i].id] += a[i].qty * a[i].rate;
        seen[a[i].id] = 1;
    }
    for (int id = 0; id < MAXID; id++)
        if (seen[id] && (best < 0 || total[id] > total[best])) best = id;
    return best;
}
/* Task 3: parallel arrays */
__attribute__((noinline)) static int bill_soa(const int *ids, const int *qty,
                                              const double *rate, size_t m)
{
    int best = -1;
    memset(total, 0, sizeof total); memset(seen, 0, sizeof seen);
    for (size_t i = 0; i < m; i++) {
        total[ids[i]] += qty[i] * rate[i];
        seen[ids[i]] = 1;
    }
    for (int id = 0; id < MAXID; id++)
        if (seen[id] && (best < 0 || total[id] > total[best])) best = id;
    return best;
}
static void print_bills(int best)
{
    if (best < 0) { puts("No valid records: nothing to bill."); return; }
    puts("\nStudent bills");
    for (int id = 0; id < MAXID; id++)
        if (seen[id]) printf("%-6d %-12s %10.2f\n", id,
                             recs[search_rec(id)].name, total[id]);
    printf("Highest bill: %d %s (%.2f)\n", best, recs[search_rec(best)].name, total[best]);
}

int main(int argc, char **argv)
{
    const char *mode = argc > 2 ? argv[2] : "list";
    if (!strcmp(mode, "sizes")) { /* Task 4 */
        printf("char=%zu int=%zu float=%zu double=%zu MealRecord=%zu\n",
               sizeof(char), sizeof(int), sizeof(float), sizeof(double),
               sizeof(struct MealRecord));
        printf("offsetof: id=%zu name=%zu meal=%zu qty=%zu rate=%zu\n",
               offsetof(struct MealRecord, id), offsetof(struct MealRecord, name),
               offsetof(struct MealRecord, meal), offsetof(struct MealRecord, qty),
               offsetof(struct MealRecord, rate));
        return 0;
    }
    if (argc < 2 || !read_file(argv[1])) return 1;
    int *ids = malloc((n + 1) * sizeof *ids), *qty = malloc((n + 1) * sizeof *qty);
    double *rate = malloc((n + 1) * sizeof *rate);
    if (!ids || !qty || !rate) return 1;
    for (size_t i = 0; i < n; i++) {
        ids[i] = recs[i].id; qty[i] = recs[i].qty; rate[i] = recs[i].rate;
    }
    if (!strcmp(mode, "list")) {
        print_raw();
        print_bills(bill_aos(recs, n));
        printf("Parallel-array result: highest id = %d\n", bill_soa(ids, qty, rate, n));
    } else if (!strcmp(mode, "stats")) { /* Task 9 */
        printf("| %zu | %zu | %zu | %zu |\n", n, rejected,
               n * sizeof recs[0], n * (2 * sizeof(int) + sizeof(double)));
    } else if (!strcmp(mode, "time")) { /* Task 11 */
        const int runs = 10, reps = 200;
        volatile int sink = 0;
        clock_t s = clock();
        for (int i = 0; i < runs * reps; i++) { sink = bill_aos(recs, n); BARRIER(); }
        double a = 1e3 * (double)(clock() - s) / CLOCKS_PER_SEC / (runs * reps);
        s = clock();
        for (int i = 0; i < runs * reps; i++) { sink = bill_soa(ids, qty, rate, n); BARRIER(); }
        double b = 1e3 * (double)(clock() - s) / CLOCKS_PER_SEC / (runs * reps);
        printf("| %zu | %.4f | %.4f |\n", n, a, b);
        (void)sink;
    } else { /* demo of insert / search / delete */
        struct MealRecord r = {999, "Demo", 'L', 1, 50.0};
        printf("records=%zu\n", n);
        insert_rec(r);            printf("after insert: records=%zu\n", n);
        long p = search_rec(999); printf("search 999: index %ld\n", p);
        delete_rec((size_t)p);    printf("after delete: records=%zu, search 999: %ld\n", n, search_rec(999));
    }
    free(ids); free(qty); free(rate); free(recs);
    return 0;
}
