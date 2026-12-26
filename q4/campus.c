/* Q4: smart campus. Usage: ./campus [limits|structures|shifts|time|graph|wrap] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <time.h>
#define B 8
struct LNode { int v; struct LNode *next; };
static char bname[B][20], dname[B][20];
static int adj[B][B], parent[B];

static void load(void)
{
    FILE *f = fopen("campus.txt", "r");
    int n, a, b;
    if (!f || fscanf(f, "%*s %d", &n) != 1) exit(1);
    for (int i = 0; i < B; i++) if (fscanf(f, "%19s", bname[i]) != 1) exit(1);
    if (fscanf(f, "%*s %d", &n) != 1) exit(1);
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%d %d", &a, &b) != 2) exit(1);
        adj[a][b] = adj[b][a] = 1;
    }
    if (fscanf(f, "%*s %d", &n) != 1) exit(1);
    for (int i = 0; i < B; i++) if (fscanf(f, "%19s %d", dname[i], &parent[i]) != 2) exit(1);
    fclose(f);
}
static struct LNode *node(int v, struct LNode *next)
{
    struct LNode *p = malloc(sizeof *p);
    if (!p) exit(1);
    p->v = v; p->next = next;
    return p;
}
static void structures(void)
{
    int arr[B], stack[B], top = 0, queue[B], front = 0, rear = 0;
    struct LNode *head = NULL, **tail = &head;
    for (int i = 0; i < B; i++) {
        arr[i] = i; stack[top++] = i; queue[rear++] = i;
        *tail = node(i, NULL); tail = &(*tail)->next;
    }
    printf("Array (index order): ");
    for (int i = 0; i < B; i++) printf("%s ", bname[arr[i]]);
    printf("\nLinked list (head to tail): ");
    for (struct LNode *p = head; p; p = p->next) printf("%s ", bname[p->v]);
    printf("\nStack (pop order, LIFO): ");
    while (top) printf("%s ", bname[stack[--top]]);
    printf("\nQueue (dequeue order, FIFO): ");
    while (front < rear) printf("%s ", bname[queue[front++]]);
    printf("\nNeighbours of %s: ", bname[0]);
    for (int j = 0; j < B; j++) if (adj[0][j]) printf("%s ", bname[j]);
    printf("\nChildren of %s: ", dname[0]);
    for (int j = 0; j < B; j++) if (parent[j] == 0) printf("%s ", dname[j]);
    putchar('\n');
    while (head) { struct LNode *p = head; head = p->next; free(p); }
}
/* Task 4: insertion returning work done */
static long arr_insert(int *a, long n, long pos, int v)
{
    long shifts = 0;
    for (long i = n; i > pos; i--) { a[i] = a[i - 1]; shifts++; }
    a[pos] = v;
    return shifts;
}
static long list_insert(struct LNode **head, long pos, int v)
{
    long hops = 0;
    if (pos == 0) { *head = node(v, *head); return 0; }
    struct LNode *p = *head;
    for (long i = 0; i < pos - 1; i++) { p = p->next; hops++; }
    p->next = node(v, p->next);
    return hops;
}
static void shifts(void)
{
    puts("| n | position | array shifts | list hops |");
    puts("|---|---|---|---|");
    for (long n = 1000; n <= 10000; n *= 10) {
        long pos[3] = {0, n / 2, n};
        const char *nm[3] = {"front", "middle", "end"};
        for (int k = 0; k < 3; k++) {
            int *a = calloc((size_t)n + 1, sizeof *a);
            struct LNode *head = NULL;
            for (long i = 0; i < n; i++) head = node(0, head);
            printf("| %ld | %s | %ld | %ld |\n", n, nm[k],
                   arr_insert(a, n, pos[k], 1), list_insert(&head, pos[k], 1));
            free(a);
            while (head) { struct LNode *p = head; head = p->next; free(p); }
        }
    }
}
static void timing(void)
{
    puts("| n | array (ms) | linked list (ms) |");
    puts("|---|---|---|");
    for (long n = 100000; n <= 1000000; n *= 10) {
        int *a = malloc((size_t)n * sizeof *a);
        struct LNode *head = NULL;
        for (long i = n - 1; i >= 0; i--) { a[i] = 1; head = node(1, head); }
        volatile long sink = 0;
        clock_t s = clock();
        for (int r = 0; r < 10; r++) {
            long sum = 0;
            for (long i = 0; i < n; i++) sum += a[i];
            __asm__ volatile("" ::: "memory"); sink += sum;
        }
        double ta = 1e3 * (double)(clock() - s) / CLOCKS_PER_SEC / 10;
        s = clock();
        for (int r = 0; r < 10; r++) {
            long sum = 0;
            for (struct LNode *p = head; p; p = p->next) sum += p->v;
            __asm__ volatile("" ::: "memory"); sink += sum;
        }
        double tl = 1e3 * (double)(clock() - s) / CLOCKS_PER_SEC / 10;
        printf("| %ld | %.3f | %.3f |\n", n, ta, tl);
        free(a);
        while (head) { struct LNode *p = head; head = p->next; free(p); }
    }
}
static void limits(void)
{
    puts("| Type | Size (bytes) | Minimum | Maximum |");
    puts("|---|---|---|---|");
    printf("| char | %zu | %d | %d |\n", sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("| short | %zu | %d | %d |\n", sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("| int | %zu | %d | %d |\n", sizeof(int), INT_MIN, INT_MAX);
    printf("| long | %zu | %ld | %ld |\n", sizeof(long), LONG_MIN, LONG_MAX);
    printf("| float | %zu | %e (smallest positive) | %e |\n", sizeof(float), FLT_MIN, FLT_MAX);
    printf("| double | %zu | %e (smallest positive) | %e |\n", sizeof(double), DBL_MIN, DBL_MAX);
}
static void wrap(void)
{
    unsigned char c = UCHAR_MAX; c = (unsigned char)(c + 1);
    unsigned int u = UINT_MAX; u = u + 1u;
    volatile double d1 = 0.1, d2 = 0.2;
    volatile float f1 = 0.1f, f2 = 0.2f;
    double ds = d1 + d2; float fs = f1 + f2;
    printf("unsigned char 255 + 1 = %u\n", (unsigned)c);
    printf("unsigned int %u + 1 = %u\n", UINT_MAX, u);
    printf("double: 0.1+0.2 = %.20f, ==0.3 ? %s\n", ds, ds == 0.3 ? "true" : "false");
    printf("float : 0.1f+0.2f = %.20f, ==0.3f ? %s\n", fs, fs == 0.3f ? "true" : "false");
}
static void graph(void)
{
    enum { V = 100, E = 300 };
    struct GNode { int v; struct GNode *next; };
    static int m[V][V];
    struct GNode *list[V] = {0};
    size_t bytes = sizeof list;
    int edges = 0;
    for (int d = 1; d < V && edges < E; d++)
        for (int i = 0; i + d < V && edges < E; i++, edges++) {
            int e[2] = {i, i + d};
            m[i][i + d] = m[i + d][i] = 1;
            for (int k = 0; k < 2; k++) {
                struct GNode *p = malloc(sizeof *p);
                p->v = e[1 - k]; p->next = list[e[k]]; list[e[k]] = p;
                bytes += sizeof *p;
            }
        }
    puts("| Representation | Formula | Bytes |");
    puts("|---|---|---|");
    printf("| Adjacency matrix (int) | V x V x %zu | %zu |\n", sizeof(int), sizeof m);
    printf("| Adjacency list (undirected) | V x %zu + 2E x %zu | %zu |\n",
           sizeof(struct GNode *), sizeof(struct GNode), bytes);
    for (int i = 0; i < V; i++)
        while (list[i]) { struct GNode *p = list[i]; list[i] = p->next; free(p); }
}
int main(int argc, char **argv)
{
    const char *m = argc > 1 ? argv[1] : "structures";
    load();
    if (!strcmp(m, "limits")) limits();
    else if (!strcmp(m, "wrap")) wrap();
    else if (!strcmp(m, "shifts")) shifts();
    else if (!strcmp(m, "time")) timing();
    else if (!strcmp(m, "graph")) graph();
    else structures();
    return 0;
}
