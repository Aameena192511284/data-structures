**Saveetha School of Engineering, SIMATS**

**Department of Computer Science and Engineering**

**CSA03 Data Structures – Assignment 1 (CO1)**

Unit I: Basics, ADT, Arrays, Recursion and Performance Analysis

**Name:** Aameena I  
**Register number:** 192511284

**GitHub repository:** ______________________________

**Build and test environment:** gcc 13.3.0, Ubuntu 24.04.5 LTS, flags `-std=c99 -O2 -Wall -Wextra` (`-O0` or sanitizer flags where stated). Timings use `clock()`; they vary from machine to machine.

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# Question 1: Data, Data Objects and Data Structures: Hostel Mess Billing

## Implementation (Tasks 1–4)

**mess.c**

~~~~c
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
~~~~

### Input file mess.txt (lines 5 and 10 are deliberately malformed)

*mess.txt:*

~~~~
101 Arun L 1 60.00
102 Bala L 3 60.00
103 Charu B 1 30.00
104 Divya D 1 50.00
106 Gita L 2
105 Farhan L 3 60.00
101 Arun B 3 30.00
102 Bala B 1 30.00
103 Charu B 2 30.00
107 Hari X 1 40.00
104 Divya L 1 60.00
105 Farhan B 1 30.00
101 Arun D 2 50.00
103 Charu B 3 30.00
~~~~

### Tasks 1–3: records, rejected lines and bills

*Output:*

~~~~
Line 5 rejected: missing or extra field
Line 10 rejected: meal type is not B, L or D
ID     Name         Meal  Qty     Rate
101    Arun         L       1    60.00
102    Bala         L       3    60.00
103    Charu        B       1    30.00
104    Divya        D       1    50.00
105    Farhan       L       3    60.00
101    Arun         B       3    30.00
102    Bala         B       1    30.00
103    Charu        B       2    30.00
104    Divya        L       1    60.00
105    Farhan       B       1    30.00
101    Arun         D       2    50.00
103    Charu        B       3    30.00

Student bills
101    Arun             250.00
102    Bala             210.00
103    Charu            180.00
104    Divya            110.00
105    Farhan           210.00
Highest bill: 101 Arun (250.00)
Parallel-array result: highest id = 101
~~~~

### Task 4: sizes and offsets

*Output:*

~~~~
char=1 int=4 float=4 double=8 MealRecord=48
offsetof: id=0 name=4 meal=34 qty=36 rate=40
~~~~

## Design and Analysis (Tasks 5–8)

### Task 5: Definitions

|Term|Definition|Mess example|
|---|---|---|
|Data|Raw facts without context|101, Arun, L, 1, 60.00|
|Data item|A single unit of data|qty = 1|
|Data object|A set of values of one kind|All valid meal types {B, L, D}; the set of student IDs|
|Data structure|Organisation of data together with the operations on it|Array of MealRecord with insert, search, delete|
|Information|Processed data that supports a decision|Arun has the highest bill, Rs. 250|

### Task 6: Memory layout of MealRecord (48 bytes)

~~~~
offset: 0       4                             34    35    36      40           48
        +-------+-----------------------------+-----+-----+-------+------------+
        |  id   |          name[30]           |meal | pad |  qty  |    rate    |
        | 4 B   |            30 B             | 1 B | 1 B |  4 B  |    8 B     |
        +-------+-----------------------------+-----+-----+-------+------------+
~~~~

`qty` must start at a multiple of 4, so one padding byte follows `meal`. `rate` starts at 40, already a multiple of 8. There is no tail padding because 48 is a multiple of 8.

### Task 7: Array of structures against parallel arrays

|Aspect|Array of structures|Parallel arrays|
|---|---|---|
|Access pattern|All fields of one record are adjacent; good for printing or moving a whole record|Each field is contiguous; good when a scan needs only id, qty and rate|
|Memory per record|48 B (includes name, meal and 1 B padding)|16 B for id, qty, rate only; names and meals would need two more arrays (31 B)|
|Code clarity|One variable per record; insert and delete move one object|Several arrays must be kept in step; easy to introduce index errors|

### Task 8: Why a data structure is organisation plus operations

The array of `MealRecord` fixes the **organisation**: records are contiguous and record *i* is at base + i × 48. That alone does not say how it behaves. The **operations** complete the definition: `insert_rec` appends at the end and doubles the capacity when full (amortised O(1)); `search_rec` scans by id (O(n)); `delete_rec` shifts later records left to keep the array gap-free (O(n)). The same memory used with push and pop only would be a stack, and kept sorted by id it would allow O(log n) search but O(n) insertion. The demonstration below runs all three operations.

*Output:*

~~~~
records=12
after insert: records=13
search 999: index 12
after delete: records=12, search 999: -1
~~~~

## Experimental Investigation (Tasks 9–12)

### Task 9: Records and bytes (name and meal are not copied into the parallel layout)

|Records read|Lines rejected|Array of structures (bytes)|Parallel arrays (bytes)|
|---|---|---|---|
| 10 | 0 | 480 | 160 |
| 1000 | 0 | 48000 | 16000 |
| 10000 | 0 | 480000 | 160000 |

### Task 10: Boundary tests

Inputs: empty file; a line without the rate; quantity 0; rate −60; a name of 40 characters. Quantity 0 is accepted as a zero-value entry; a negative rate is rejected.

*Output:*

~~~~
--- empty ---
ID     Name         Meal  Qty     Rate
No valid records: nothing to bill.
Parallel-array result: highest id = -1
--- missing ---
Line 1 rejected: missing or extra field
ID     Name         Meal  Qty     Rate
No valid records: nothing to bill.
Parallel-array result: highest id = -1
--- qty0 ---
ID     Name         Meal  Qty     Rate
101    Arun         L       0    60.00

Student bills
101    Arun               0.00
Highest bill: 101 Arun (0.00)
Parallel-array result: highest id = 101
--- neg ---
Line 1 rejected: negative rate
ID     Name         Meal  Qty     Rate
No valid records: nothing to bill.
Parallel-array result: highest id = -1
--- long ---
Line 1 rejected: name longer than 29 characters
ID     Name         Meal  Qty     Rate
No valid records: nothing to bill.
Parallel-array result: highest id = -1
~~~~

### Task 11: Time per bill computation (10 runs × 200 repetitions)

|Records|Array of structures (ms)|Parallel arrays (ms)|
|---|---|---|
| 1000 | 0.0029 | 0.0025 |
| 10000 | 0.0164 | 0.0142 |
| 100000 | 0.1849 | 0.0887 |

At 1,000 and 10,000 records the data fits in cache and the two layouts are close. At 100,000 records the structure array (4.8 MB) is about twice as slow as the parallel arrays (1.6 MB), because every 48-byte record loaded carries bytes the bill never uses.

### Task 12: Member order

**reorder.c**

~~~~c
/* Task 12 */
#include <stdio.h>
struct A { int id; char name[30]; char meal; int qty; double rate; };
struct B { char meal; double rate; char name[30]; int id; int qty; };
struct C { double rate; int id; int qty; char name[30]; char meal; };
struct D { char name[30]; double rate; char meal; int id; int qty; };
int main(void)
{
    puts("| Member order | sizeof | Padding bytes |");
    puts("|---|---|---|");
    printf("| id, name, meal, qty, rate (original) | %zu | %zu |\n", sizeof(struct A), sizeof(struct A) - 47);
    printf("| meal, rate, name, id, qty | %zu | %zu |\n", sizeof(struct B), sizeof(struct B) - 47);
    printf("| rate, id, qty, name, meal | %zu | %zu |\n", sizeof(struct C), sizeof(struct C) - 47);
    printf("| name, rate, meal, id, qty | %zu | %zu |\n", sizeof(struct D), sizeof(struct D) - 47);
    return 0;
}
~~~~

| Member order | sizeof | Padding bytes |
|---|---|---|
| id, name, meal, qty, rate (original) | 48 | 1 |
| meal, rate, name, id, qty | 56 | 9 |
| rate, id, qty, name, meal | 48 | 1 |
| name, rate, meal, id, qty | 56 | 9 |

The least padding (1 byte, size 48) comes from *id, name, meal, qty, rate* and *rate, id, qty, name, meal*. The members total 47 bytes and the alignment is 8, so 48 is the smallest possible size.

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# Question 2: Abstract Data Types: Hospital OPD Token Queue

## Implementation (Tasks 1–4)

### Task 1: ADT specification

*queue_spec.txt:*

~~~~
ADT Queue of integer tokens (FIFO), capacity N
Create()      pre: none                post: returns an empty queue, size 0
Enqueue(q,x)  pre: q valid, not full   post: x is the new rear, size+1; returns 1. If full: q unchanged, returns 0
Dequeue(q,&x) pre: q valid, not empty  post: x = old front, removed, size-1; returns 1. If empty: q unchanged, returns 0
Front(q,&x)   pre: q valid, not empty  post: x = front, q unchanged; returns 1. If empty: returns 0
IsEmpty(q)    pre: q valid             post: 1 iff size = 0
IsFull(q)     pre: q valid             post: 1 iff size = N
Size(q)       pre: q valid             post: number of tokens, 0..N
~~~~

**queue.h**

~~~~c
#ifndef QUEUE_H
#define QUEUE_H
#include <stddef.h>
#ifndef N
#define N 5
#endif
typedef struct Queue Queue;
Queue *q_create(void);
void   q_destroy(Queue *q);
int    q_enqueue(Queue *q, int x);
int    q_dequeue(Queue *q, int *x);
int    q_front(const Queue *q, int *x);
int    q_is_empty(const Queue *q);
int    q_is_full(const Queue *q);
int    q_size(const Queue *q);
int    q_front_index(const Queue *q);
int    q_rear_index(const Queue *q);
size_t q_bytes(int tokens);   /* memory needed to hold that many tokens */
#endif
~~~~

### Task 2: Circular array

**queue_array.c**

~~~~c
/* Circular array implementation */
#include <stdlib.h>
#include "queue.h"
struct Queue { int data[N]; int front, rear, size; };

Queue *q_create(void)
{
    Queue *q = malloc(sizeof *q);
    if (q) { q->front = 0; q->rear = N - 1; q->size = 0; }
    return q;
}
void q_destroy(Queue *q) { free(q); }
int q_is_empty(const Queue *q) { return q->size == 0; }
int q_is_full(const Queue *q)  { return q->size == N; }
int q_size(const Queue *q)     { return q->size; }
int q_enqueue(Queue *q, int x)
{
    if (q_is_full(q)) return 0;
    q->rear = (q->rear + 1) % N;
    q->data[q->rear] = x;
    q->size++;
    return 1;
}
int q_front(const Queue *q, int *x)
{
    if (q_is_empty(q)) return 0;
    *x = q->data[q->front];
    return 1;
}
int q_dequeue(Queue *q, int *x)
{
    if (!q_front(q, x)) return 0;
    q->front = (q->front + 1) % N;
    q->size--;
    return 1;
}
int q_front_index(const Queue *q) { return q->front; }
int q_rear_index(const Queue *q)  { return q->rear; }
size_t q_bytes(int tokens) { (void)tokens; return sizeof(struct Queue); } /* array sized by N */
~~~~

### Task 3: Linked list

**queue_list.c**

~~~~c
/* Linked-list implementation, same interface and capacity rule */
#include <stdlib.h>
#include "queue.h"
struct Node { int value; struct Node *next; };
struct Queue { struct Node *head, *tail; int size, front, rear; };

Queue *q_create(void)
{
    Queue *q = malloc(sizeof *q);
    if (q) { q->head = q->tail = NULL; q->size = 0; q->front = 0; q->rear = N - 1; }
    return q;
}
int q_is_empty(const Queue *q) { return q->size == 0; }
int q_is_full(const Queue *q)  { return q->size == N; }
int q_size(const Queue *q)     { return q->size; }
int q_enqueue(Queue *q, int x)
{
    if (q_is_full(q)) return 0;
    struct Node *p = malloc(sizeof *p);
    if (!p) return 0;
    p->value = x; p->next = NULL;
    if (q->tail) q->tail->next = p; else q->head = p;
    q->tail = p;
    q->size++;
    q->rear = (q->rear + 1) % N;   /* logical index, same as array version */
    return 1;
}
int q_front(const Queue *q, int *x)
{
    if (q_is_empty(q)) return 0;
    *x = q->head->value;
    return 1;
}
int q_dequeue(Queue *q, int *x)
{
    if (!q_front(q, x)) return 0;
    struct Node *p = q->head;
    q->head = p->next;
    if (!q->head) q->tail = NULL;
    free(p);
    q->size--;
    q->front = (q->front + 1) % N;
    return 1;
}
void q_destroy(Queue *q)
{
    int x;
    if (!q) return;
    while (q_dequeue(q, &x)) { }
    free(q);
}
int q_front_index(const Queue *q) { return q->front; }
int q_rear_index(const Queue *q)  { return q->rear; }
size_t q_bytes(int tokens)
{
    return sizeof(struct Queue) + (size_t)tokens * sizeof(struct Node);
}
~~~~

### Task 4: Driver and switch

**queue.c**

~~~~c
/* Task 4: one compile flag selects the implementation */
#ifdef USE_LIST
#include "queue_list.c"
#else
#include "queue_array.c"
#endif
~~~~

**driver.c**

~~~~c
/* Uses only queue.h. Usage: ./drv ops.txt | ./drv time | ./drv bytes | ./drv axioms */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "queue.h"

int main(int argc, char **argv)
{
    Queue *q = q_create();
    if (!q || argc < 2) return 1;
    if (!strcmp(argv[1], "time")) {
        long sizes[] = {100000L, 1000000L};
        for (int s = 0; s < 2; s++) {
            double sum = 0;
            volatile long sink = 0;
            for (int r = 0; r < 5; r++) {
                clock_t a = clock();
                for (long i = 0; i < sizes[s]; i++) {
                    int x = 0;
                    q_enqueue(q, (int)i); q_dequeue(q, &x); sink += x;
                }
                sum += 1e3 * (double)(clock() - a) / CLOCKS_PER_SEC;
            }
            printf("%ld pairs: mean %.3f ms\n", sizes[s], sum / 5);
        }
    } else if (!strcmp(argv[1], "bytes")) {
        printf("N=%d, bytes for 1000 tokens = %zu\n", N, q_bytes(1000));
    } else if (!strcmp(argv[1], "axioms")) {
        int x = 0;
        printf("A1 IsEmpty(Create()) = %d (expect 1)\n", q_is_empty(q));
        q_enqueue(q, 7); printf("A2 IsEmpty(Enqueue(q,7)) = %d (expect 0)\n", q_is_empty(q));
        q_front(q, &x);  printf("A3 Front(Enqueue(Create(),7)) = %d (expect 7)\n", x);
        q_dequeue(q, &x); printf("A4 Dequeue(Enqueue(Create(),7)) leaves empty = %d (expect 1)\n", q_is_empty(q));
    } else {
        FILE *fp = fopen(argv[1], "r");
        char cmd[16];
        if (!fp) { perror(argv[1]); return 1; }
        printf("%-4s %-9s %-10s %5s %4s %4s\n", "#", "Command", "Result", "front", "rear", "size");
        for (int op = 1; fscanf(fp, "%15s", cmd) == 1; op++) {
            char shown[24], res[24];
            int x = 0;
            strcpy(shown, cmd);
            if (!strcmp(cmd, "ENQ") && fscanf(fp, "%d", &x) == 1) {
                snprintf(shown, sizeof shown, "ENQ %d", x);
                strcpy(res, q_enqueue(q, x) ? "OK" : "FULL");
            } else if (!strcmp(cmd, "DEQ")) {
                if (q_dequeue(q, &x)) snprintf(res, sizeof res, "%d", x); else strcpy(res, "EMPTY");
            } else if (!strcmp(cmd, "FRONT")) {
                if (q_front(q, &x)) snprintf(res, sizeof res, "%d", x); else strcpy(res, "EMPTY");
            } else if (!strcmp(cmd, "SIZE")) {
                snprintf(res, sizeof res, "%d", q_size(q));
            } else strcpy(res, "BAD");
            printf("%-4d %-9s %-10s %5d %4d %4d\n", op, shown, res,
                   q_front_index(q), q_rear_index(q), q_size(q));
        }
        fclose(fp);
    }
    q_destroy(q);
    return 0;
}
~~~~

Compile with `gcc driver.c queue.c` for the array version and add `-DUSE_LIST` for the linked list.

## Design and Analysis (Tasks 5–8)

### Task 5: Axioms

|#|Axiom|Array|List|
|---|---|---|---|
|A1|IsEmpty(Create()) = true|holds|holds|
|A2|IsEmpty(Enqueue(q, x)) = false|holds|holds|
|A3|Front(Enqueue(Create(), x)) = x|holds|holds|
|A4|Dequeue(Enqueue(Create(), x)) leaves an empty queue|holds|holds|

*Array version (the list version prints the same):*

~~~~
A1 IsEmpty(Create()) = 1 (expect 1)
A2 IsEmpty(Enqueue(q,7)) = 0 (expect 0)
A3 Front(Enqueue(Create(),7)) = 7 (expect 7)
A4 Dequeue(Enqueue(Create(),7)) leaves empty = 1 (expect 1)
~~~~

### Task 6: Trace of the circular queue, capacity 5 (start: front 0, rear 4, size 0)

*Output:*

~~~~
#    Command   Result     front rear size
1    ENQ 101   OK             0    0    1
2    ENQ 102   OK             0    1    2
3    ENQ 103   OK             0    2    3
4    ENQ 104   OK             0    3    4
5    ENQ 105   OK             0    4    5
6    ENQ 106   FULL           0    4    5
7    DEQ       101            1    4    4
8    DEQ       102            2    4    3
9    ENQ 106   OK             2    0    4
10   ENQ 107   OK             2    1    5
11   DEQ       103            3    1    4
~~~~

### Task 7: Comparison

|Aspect|Circular array|Linked list|
|---|---|---|
|Capacity limit|Fixed at compile time (N)|Heap memory; limited to N here to honour the specification|
|Memory per element|4 B|16 B node (plus allocator overhead)|
|Time per operation|O(1), no allocation|O(1), one malloc or free|
|Failure mode|Full queue: returns 0|Full (N) or malloc failure: returns 0|

### Task 8: Abstraction and information hiding

Only the implementation file selected at compile time changed. The driver source, the header, the function names and the return values stayed the same. The driver sees an incomplete type `Queue`, so it cannot depend on arrays or nodes. This is abstraction (using *what* the queue does) supported by information hiding (keeping *how* private).

## Experimental Investigation (Tasks 9–12)

### Task 9: Both outputs side by side

*Output:*

~~~~
ARRAY                                         | LINKED LIST
#    Command   Result     front rear size     | #    Command   Result     front rear size
1    ENQ 101   OK             0    0    1     | 1    ENQ 101   OK             0    0    1
2    ENQ 102   OK             0    1    2     | 2    ENQ 102   OK             0    1    2
3    ENQ 103   OK             0    2    3     | 3    ENQ 103   OK             0    2    3
4    ENQ 104   OK             0    3    4     | 4    ENQ 104   OK             0    3    4
5    ENQ 105   OK             0    4    5     | 5    ENQ 105   OK             0    4    5
6    ENQ 106   FULL           0    4    5     | 6    ENQ 106   FULL           0    4    5
7    DEQ       101            1    4    4     | 7    DEQ       101            1    4    4
8    DEQ       102            2    4    3     | 8    DEQ       102            2    4    3
9    ENQ 106   OK             2    0    4     | 9    ENQ 106   OK             2    0    4
10   ENQ 107   OK             2    1    5     | 10   ENQ 107   OK             2    1    5
11   DEQ       103            3    1    4     | 11   DEQ       103            3    1    4
~~~~

### Task 10: Empty, full, wrap-around, capacities 1 and 2

*Capacity 5: dequeue on empty, enqueue on full, wrap-around:*

~~~~
#    Command   Result     front rear size
1    DEQ       EMPTY          0    4    0
2    ENQ 1     OK             0    0    1
3    ENQ 2     OK             0    1    2
4    ENQ 3     OK             0    2    3
5    ENQ 4     OK             0    3    4
6    ENQ 5     OK             0    4    5
7    ENQ 6     FULL           0    4    5
8    DEQ       1              1    4    4
9    DEQ       2              2    4    3
10   DEQ       3              3    4    2
11   DEQ       4              4    4    1
12   DEQ       5              0    4    0
13   ENQ 7     OK             0    0    1
14   FRONT     7              0    0    1
15   SIZE      1              0    0    1
~~~~

*Capacity 1:*

~~~~
#    Command   Result     front rear size
1    DEQ       EMPTY          0    0    0
2    ENQ 1     OK             0    0    1
3    ENQ 2     FULL           0    0    1
4    DEQ       1              0    0    0
5    ENQ 3     OK             0    0    1
6    ENQ 4     FULL           0    0    1
7    DEQ       3              0    0    0
8    FRONT     EMPTY          0    0    0
~~~~

*Capacity 2:*

~~~~
#    Command   Result     front rear size
1    DEQ       EMPTY          0    1    0
2    ENQ 1     OK             0    0    1
3    ENQ 2     OK             0    1    2
4    DEQ       1              1    1    1
5    ENQ 3     OK             1    0    2
6    ENQ 4     FULL           1    0    2
7    DEQ       2              0    0    1
8    FRONT     3              0    0    1
~~~~

*diff of array and list outputs:*

~~~~
edge identical
cap1 identical
cap2 identical
script identical
~~~~

### Task 11: Enqueue–dequeue pairs, mean of 5 runs

*Array:*

~~~~
100000 pairs: mean 0.377 ms
1000000 pairs: mean 3.882 ms
~~~~

*Linked list:*

~~~~
100000 pairs: mean 1.438 ms
1000000 pairs: mean 14.174 ms
~~~~

The list is about 3.7 times slower because each pair calls `malloc` and `free`. Both scale linearly with the number of pairs.

### Task 12: Bytes for 1,000 waiting tokens

*Array (N = 1000):*

~~~~
N=1000, bytes for 1000 tokens = 4012
~~~~

*Linked list:*

~~~~
N=1000, bytes for 1000 tokens = 16032
~~~~

|Implementation|Calculation|Bytes|
|---|---|---|
|Array|1000 × 4 + front, rear, size (3 × 4)|4,012|
|Linked list|header 32 + 1000 × node 16 (4 data, 4 padding, 8 pointer)|16,032|

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# Question 3: Realization of an ADT in C: Text Editor Undo History

## Implementation (Tasks 1–4)

**stack.h**

~~~~c
#ifndef STACK_H
#define STACK_H
#include <stddef.h>
typedef struct Stack Stack;                 /* opaque type */
typedef enum { ST_OK, ST_EMPTY, ST_NOMEM } StStatus;
Stack   *st_create(void);
void     st_destroy(Stack *s);
StStatus st_push(Stack *s, int value);
StStatus st_pop(Stack *s, int *value);
StStatus st_peek(const Stack *s, int *value);
size_t   st_size(const Stack *s);
int      st_is_empty(const Stack *s);
#endif
~~~~

**stack.c**

~~~~c
#include <stdlib.h>
#include "stack.h"
struct Stack { int *data; size_t top; size_t capacity; };

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (!s) return NULL;
    s->capacity = 4; s->top = 0;
    s->data = malloc(s->capacity * sizeof *s->data);
    if (!s->data) { free(s); return NULL; }
    return s;
}
void st_destroy(Stack *s) { if (s) { free(s->data); free(s); } }
StStatus st_push(Stack *s, int value)
{
    if (s->top == s->capacity) {
        size_t nc = s->capacity * 2;
        int *p = realloc(s->data, nc * sizeof *p);
        if (!p) return ST_NOMEM;            /* old block is still valid */
        s->data = p; s->capacity = nc;
    }
    s->data[s->top++] = value;
    return ST_OK;
}
StStatus st_peek(const Stack *s, int *value)
{
    if (s->top == 0) return ST_EMPTY;
    *value = s->data[s->top - 1];
    return ST_OK;
}
StStatus st_pop(Stack *s, int *value)
{
    StStatus r = st_peek(s, value);
    if (r == ST_OK) s->top--;
    return r;
}
size_t st_size(const Stack *s) { return s->top; }
int st_is_empty(const Stack *s) { return s->top == 0; }
~~~~

**main.c**

~~~~c
#include <stdio.h>
#include "stack.h"

int main(void)
{
    Stack *s = st_create();
    FILE *fp = fopen("edits.txt", "r");
    char tok[32];
    long actions = 0, pushes = 0, pops = 0;
    if (!s || !fp) { fputs("setup failed\n", stderr); return 1; }
    while (fscanf(fp, "%31s", tok) == 1) {
        int v, k;
        if (tok[0] == 'U') {
            if (fscanf(fp, "%d", &k) != 1) break;
            while (k-- > 0 && st_pop(s, &v) == ST_OK) pops++;
        } else if (sscanf(tok, "%d", &v) == 1) {
            if (st_push(s, v) != ST_OK) { fputs("out of memory\n", stderr); break; }
            pushes++;
            if (++actions % 1000 == 0 && st_peek(s, &v) == ST_OK)
                printf("after %5ld actions: size=%5zu top=%d\n", actions, st_size(s), v);
        }
    }
    fclose(fp);
    printf("pushes=%ld successful_pops=%ld final_size=%zu check(pushes-pops)=%ld %s\n",
           pushes, pops, st_size(s), pushes - pops,
           (long)st_size(s) == pushes - pops ? "PASS" : "FAIL");
#ifndef NO_DESTROY
    st_destroy(s);
#endif
    return 0;
}
~~~~

**bad.c**

~~~~c
#include "stack.h"
int main(void)
{
    Stack *s = st_create();
    s->top = 0;          /* illegal: representation is hidden */
    st_destroy(s);
    return 0;
}
~~~~

*Compiler error for bad.c:*

~~~~
bad.c: In function 'main':
bad.c:5:6: error: invalid use of incomplete typedef 'Stack'
    5 |     s->top = 0;          /* illegal: representation is hidden */
      |      ^~
~~~~

**Makefile**

~~~~makefile
CFLAGS = -std=c99 -Wall -Wextra -O2
editor: main.o stack.o
	$(CC) $(CFLAGS) main.o stack.o -o editor
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c
stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c
clean:
	rm -f *.o editor
~~~~

## Design and Analysis (Tasks 5–8)

### Task 5: Header, source and opaque type

The header `stack.h` is the public contract (types and prototypes); `stack.c` holds the definitions. Include guards stop the header being processed twice in one translation unit. `typedef struct Stack Stack;` declares the name without the members, so client code can hold a pointer but cannot read `s->top`.

~~~~
  +----------+   #include    +-----------+   #include    +-----------+
  |  main.c  | ------------> |  stack.h  | <------------ |  stack.c  |
  +----------+               +-----------+               +-----------+
       | compile                                               | compile
       v                                                       v
    main.o  ------------------------ link ------------------ stack.o  ---> editor
~~~~

### Task 6: One growth step (capacity 4 to 8)

~~~~
BEFORE                                   AFTER st_push(s, e)
s --> [data | top=4 | capacity=4]        s --> [data | top=5 | capacity=8]
        |                                        |
        v                                        v
      [a|b|c|d]                                [a|b|c|d|e|_|_|_]
~~~~

`st_create` allocates the struct and the data array. `st_push` calls `realloc`, which may extend the block or move it and free the old one. `st_destroy` frees the data array first and then the struct. The caller only has to call `st_destroy`.

### Task 7: Amortised analysis

With doubling from capacity 4, copies happen at sizes 4, 8, 16, …, 2^k < n. Their sum is 4 + 8 + … + 2^k < 2 × 2^k < 2n, so n pushes cost fewer than 2n copies: **O(n)** in total, **O(1) amortised** per push.

With growth by +10, a copy happens every 10 pushes at sizes 4, 14, 24, …, giving about n/10 copies of average size n/2, a total of about n²/20: **O(n²)** in total, O(n) amortised per push.

### Task 8: Error handling

|Method|Behaviour|Suitable for|
|---|---|---|
|Return code|Caller decides what to do|Expected conditions such as an empty stack|
|assert()|Aborts; disabled by NDEBUG|Programmer errors and invariants|
|exit()|Ends the whole program|Unrecoverable failure in an application, not in a library|

`st_pop` uses a return code. Undo on an empty history is a normal user action, so the editor must not be terminated.

## Experimental Investigation (Tasks 9–12)

### Task 9: Replay of 10,000 edits with random undos

*Output:*

~~~~
after  1000 actions: size=  638 top=879
after  2000 actions: size= 1421 top=427
after  3000 actions: size= 2132 top=924
after  4000 actions: size= 2745 top=622
after  5000 actions: size= 3458 top=412
after  6000 actions: size= 4161 top=330
after  7000 actions: size= 4849 top=297
after  8000 actions: size= 5423 top=994
after  9000 actions: size= 6154 top=439
after 10000 actions: size= 6837 top=165
pushes=10000 successful_pops=3163 final_size=6837 check(pushes-pops)=6837 PASS
~~~~

### Task 10: AddressSanitizer / LeakSanitizer

*With st_destroy (no report, clean exit):*

~~~~
exit status 0
~~~~

*Built with -DNO_DESTROY:*

~~~~

=================================================================
==609==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 24 byte(s) in 1 object(s) allocated from:
    #0 0x7f5da84fd9c7 in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:69
    #1 0x557747ea1913 in st_create /home/claude/a1/q3/stack.c:7
    #2 0x7f5da802a28a in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x2a28a) (BuildId: 36332baa6d9a6dea0fc8a69c4fabb902da2741ed)
    #3 0x557747ea1834 in _start (/home/claude/a1/q3/leak+0x1834) (BuildId: 30b2b064810fcd9f9cee36fc77b23ed997f1d2cf)

Indirect leak of 32768 byte(s) in 1 object(s) allocated from:
    #0 0x7f5da84fc778 in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:85
    #1 0x557747ea1ab5 in st_push /home/claude/a1/q3/stack.c:19

SUMMARY: AddressSanitizer: 32792 byte(s) leaked in 2 allocation(s).
exit status 1
~~~~

### Task 11: Doubling against +10, 100,000 pushes

**growth.c**

~~~~c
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
~~~~

| Growth | realloc calls | elements copied | time (ms) |
|---|---|---|---|
| doubling | 15 | 131068 | 0.037 |
| +10 | 10000 | 499990000 | 0.151 |

*Elements copied* is the logical worst case, counted as if every `realloc` moved the block. The measured time gap (about 4×) is far smaller than the copy count suggests because the C library can often extend a block or remap its pages without copying. The analysis still gives the guaranteed bound.

### Task 12: Linked-list storage, same stack.h and main.c

**stack_list.c**

~~~~c
/* Task 12: linked-list storage behind the same stack.h */
#include <stdlib.h>
#include "stack.h"
struct Node { int value; struct Node *next; };
struct Stack { struct Node *head; size_t count; };

Stack *st_create(void) { return calloc(1, sizeof(Stack)); }
StStatus st_push(Stack *s, int value)
{
    struct Node *p = malloc(sizeof *p);
    if (!p) return ST_NOMEM;
    p->value = value; p->next = s->head; s->head = p; s->count++;
    return ST_OK;
}
StStatus st_peek(const Stack *s, int *value)
{
    if (!s->head) return ST_EMPTY;
    *value = s->head->value;
    return ST_OK;
}
StStatus st_pop(Stack *s, int *value)
{
    if (st_peek(s, value) != ST_OK) return ST_EMPTY;
    struct Node *p = s->head;
    s->head = p->next; free(p); s->count--;
    return ST_OK;
}
void st_destroy(Stack *s)
{
    int v;
    if (!s) return;
    while (st_pop(s, &v) == ST_OK) { }
    free(s);
}
size_t st_size(const Stack *s) { return s->count; }
int st_is_empty(const Stack *s) { return s->count == 0; }
~~~~

*Output:*

~~~~
after  1000 actions: size=  638 top=879
after  2000 actions: size= 1421 top=427
after  3000 actions: size= 2132 top=924
after  4000 actions: size= 2745 top=622
after  5000 actions: size= 3458 top=412
after  6000 actions: size= 4161 top=330
after  7000 actions: size= 4849 top=297
after  8000 actions: size= 5423 top=994
after  9000 actions: size= 6154 top=439
after 10000 actions: size= 6837 top=165
pushes=10000 successful_pops=3163 final_size=6837 check(pushes-pops)=6837 PASS
~~~~

*diff replay.txt replay_list.txt:*

~~~~
diff: no differences
~~~~

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# Question 4: Primitive and Non-primitive, Linear and Non-linear Structures: Smart Campus Data

## Implementation (Tasks 1–4)

*campus.txt:*

~~~~
BUILDINGS 8
Admin Library CSBlock ECEBlock Mech Hostel Canteen Auditorium
CONNECTIONS 10
0 1
0 2
0 7
1 2
2 3
3 4
4 5
5 6
6 7
1 6
DEPARTMENTS 8
Engineering -1
CSE 0
ECE 0
MECH 0
AIML 1
CyberSecurity 1
VLSI 2
Robotics 3
~~~~

**campus.c**

~~~~c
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
~~~~

### Task 1: Type sizes and ranges

| Type | Size (bytes) | Minimum | Maximum |
|---|---|---|---|
| char | 1 | -128 | 127 |
| short | 2 | -32768 | 32767 |
| int | 4 | -2147483648 | 2147483647 |
| long | 8 | -9223372036854775808 | 9223372036854775807 |
| float | 4 | 1.175494e-38 (smallest positive) | 3.402823e+38 |
| double | 8 | 2.225074e-308 (smallest positive) | 1.797693e+308 |

*Wrap-around demonstration:*

~~~~
unsigned char 255 + 1 = 0
unsigned int 4294967295 + 1 = 0
double: 0.1+0.2 = 0.30000000000000004441, ==0.3 ? false
float : 0.1f+0.2f = 0.30000001192092895508, ==0.3f ? true
~~~~

### Tasks 2–3: Traversals, neighbours and children

*Output:*

~~~~
Array (index order): Admin Library CSBlock ECEBlock Mech Hostel Canteen Auditorium 
Linked list (head to tail): Admin Library CSBlock ECEBlock Mech Hostel Canteen Auditorium 
Stack (pop order, LIFO): Auditorium Canteen Hostel Mech ECEBlock CSBlock Library Admin 
Queue (dequeue order, FIFO): Admin Library CSBlock ECEBlock Mech Hostel Canteen Auditorium 
Neighbours of Admin: Library CSBlock Auditorium 
Children of Engineering: CSE ECE MECH 
~~~~

## Design and Analysis (Tasks 5–8)

### Task 5: Classification

~~~~
Data types
|-- Primitive:      int, char, float, double, pointer
|-- Non-primitive:  data structures
    |-- Linear:      array, linked list, stack, queue
    |-- Non-linear:  tree, graph
ADTs (List, Stack, Queue, Tree, Graph) are the logical specifications;
arrays and linked nodes are the ways of implementing them.
~~~~

### Task 6: Linear against non-linear

|Aspect|Linear|Non-linear|
|---|---|---|
|Relation between elements|One predecessor and one successor|One-to-many or many-to-many|
|Levels|Single level|Hierarchy or network|
|Traversal|One pass in sequence|DFS, BFS, preorder and others|
|Implementation|Usually simple|Needs links, matrices or parent arrays|
|Typical use|Queues, undo, lists|Maps, organisation charts, file systems|

### Task 7: Static (array) against dynamic (linked) storage

|Aspect|Array|Linked list|
|---|---|---|
|Size flexibility|Fixed unless reallocated|Grows and shrinks node by node|
|Access by position|O(1)|O(n)|
|Insertion|O(n) shifts|O(1) after O(n) traversal|
|Memory overhead|None per element; unused slots possible|One pointer per element plus allocator overhead|

### Task 8: Choice of structure

|Need|Structure|Reason|
|---|---|---|
|Undo history|Stack|The latest action is reversed first|
|Bus-route map|Graph (adjacency list)|Stops have many connections and the map is sparse|
|Class hierarchy|Tree|Parent–child relationship|
|Roll-number lookup|Hash table (or sorted array)|Average O(1) (or O(log n)) search by key|
|Token system|Queue|First come, first served|

## Experimental Investigation (Tasks 9–12)

### Task 9: Explanation of the outputs

*Output:*

~~~~
unsigned char 255 + 1 = 0
unsigned int 4294967295 + 1 = 0
double: 0.1+0.2 = 0.30000000000000004441, ==0.3 ? false
float : 0.1f+0.2f = 0.30000001192092895508, ==0.3f ? true
~~~~

Unsigned arithmetic is modulo 2^N, so 255 + 1 and UINT_MAX + 1 both give 0. In `double`, 0.1, 0.2 and 0.3 are inexact binary fractions and the rounded sum differs from the nearest value to 0.3, so the test is false. In `float` the rounding errors happen to produce the same value as `0.3f`, so it is true. Compare floating-point values with a tolerance.

### Task 10: Shifts and hops

| n | position | array shifts | list hops |
|---|---|---|---|
| 1000 | front | 1000 | 0 |
| 1000 | middle | 500 | 499 |
| 1000 | end | 0 | 999 |
| 10000 | front | 10000 | 0 |
| 10000 | middle | 5000 | 4999 |
| 10000 | end | 0 | 9999 |

### Task 11: Traversal time, mean of 10 runs

| n | array (ms) | linked list (ms) |
|---|---|---|
| 100000 | 0.033 | 0.188 |
| 1000000 | 0.429 | 3.173 |

Both are O(n), but the array is about 6–7 times faster. Its elements are contiguous and the address of the next one is known in advance, which suits cache prefetching. A list must read each node before it knows where the next is, and each node is larger.

### Task 12: Graph memory, V = 100, E = 300

| Representation | Formula | Bytes |
|---|---|---|
| Adjacency matrix (int) | V x V x 4 | 40000 |
| Adjacency list (undirected) | V x 8 + 2E x 16 | 10400 |

Assumptions: `sizeof(int)` = 4, pointer = 8, list node = 16 (int, padding, pointer). Matrix: 100 × 100 × 4 = 40,000. List: 100 × 8 + 600 × 16 = 10,400. Allocator bookkeeping is not counted.

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# Question 5: Arrays: Cinema Seat Booking and a Sparse Fault Grid

## Implementation (Tasks 1–4)

**cinema.c**

~~~~c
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
~~~~

*waiting.txt:*

~~~~
11 12 13 14 15 16
~~~~

*seats.txt:*

~~~~
4 5
1 0 0 1 1
0 1 1 0 0
1 1 1 0 0
0 0 0 0 1
~~~~

*grid.txt:*

~~~~
100 100
0 5 7
2 90 3
10 10 1
45 2 9
70 70 4
99 0 8
~~~~

*Output of Tasks 1, 2 and 4 (Task 3 is verified under Task 9):*

~~~~
Waiting list                : 11 12 13 14 15 16
insert 99 at 2: shifts=4
after insert                : 11 12 99 13 14 15 16
delete at 0: shifts=6
after delete                : 12 99 13 14 15 16
search 99: index 1; search 500: index -1
reverse: swaps=3
after reverse               : 16 15 14 13 99 12

Seat matrix (1 = booked) with row totals
 1 0 0 1 1  | 3
 0 1 1 0 0  | 2
 1 1 1 0 0  | 3
 0 0 0 0 1  | 1
column totals: 2 2 2 1 2
Transpose
 1 0 1 0
 0 1 1 0
 0 1 1 0
 1 0 0 0
 1 0 0 1

Triplet form
 row col val
 100 100   6
   0   5   7
   2  90   3
  10  10   1
  45   2   9
  70  70   4
  99   0   8
Transpose
 row col val
 100 100   6
   0  99   8
   2  45   9
   5   0   7
  10  10   1
  70  70   4
  90   2   3
Rebuilt full 100x100 matrix: 6 non-zeros, cell(0,5)=7
~~~~

## Design and Analysis (Tasks 5–8)

### Task 5: Address formulas

Let B be the base address and w the element size.

- 1-D, A[L..U]: Loc(A[i]) = B + (i − L)·w.
- 2-D, A[L1..U1][L2..U2], with m = U1 − L1 + 1 rows and n = U2 − L2 + 1 columns:
    - Row-major: (i − L1) full rows come first, so Loc = B + [(i − L1)·n + (j − L2)]·w.
    - Column-major: (j − L2) full columns come first, so Loc = B + [(j − L2)·m + (i − L1)]·w.

The two orders differ when (i − L1)(n − 1) ≠ (j − L2)(m − 1). They always agree for the first and last elements, and for every element if the array has a single row or column.

### Task 6: Numerical problems

**(a)** A[−5..10][3..20], B = 1000, w = 4: m = 16, n = 18.

- Row-major: 1000 + [(2+5)×18 + (7−3)]×4 = 1000 + 130×4 = **1520**
- Column-major: 1000 + [(7−3)×16 + (2+5)]×4 = 1000 + 71×4 = **1284**

**(b)** A[0..3][0..4][0..5], row-major, B = 500, w = 2: dimensions 4, 5, 6.

Loc(A[2][3][4]) = 500 + [2×5×6 + 3×6 + 4]×2 = 500 + 82×2 = **664**

### Task 7: Shifts for insertion and deletion

|Operation|Best|Average|Worst|
|---|---|---|---|
|Insert at index i (n − i shifts)|0 (end)|n/2 (positions 0..n equally likely)|n (front)|
|Delete at index i (n − 1 − i shifts)|0 (end)|(n − 1)/2|n − 1 (front)|

Average insertion: (1/(n+1)) Σ(n − i) for i = 0..n = n/2. Average deletion: (1/n) Σ(n − 1 − i) for i = 0..n−1 = (n − 1)/2.

### Task 8: When triplet form saves memory

With integers of size s, the full matrix needs m·n·s bytes and the triplet form 3(t + 1)·s bytes (one header row). Triplet is smaller when 3(t + 1) < m·n, that is **t < mn/3 − 1**. For 100 × 100: t < 3332.33, so triplet saves memory up to t = 3332 (about 33.3% non-zeros).

## Experimental Investigation (Tasks 9–12)

### Task 9: Computed against actual offsets, 6 × 8 array (bytes)

| (i, j), lower bounds 1 | computed row-major offset | actual pointer offset | column-major formula |
|---|---|---|---|
| (2, 6) | 52 | 52 | 124 |
| (1, 1) | 0 | 0 | 0 |
| (3, 1) | 64 | 64 | 8 |
| (3, 2) | 68 | 68 | 32 |
| (4, 6) | 116 | 116 | 132 |
| (1, 1) | 0 | 0 | 0 |
| (1, 7) | 24 | 24 | 144 |
| (5, 5) | 144 | 144 | 112 |
| (5, 3) | 136 | 136 | 64 |
| (5, 7) | 152 | 152 | 160 |

### Task 10: Shift counts

| n | index | insert shifts (formula n-i) | delete shifts (formula n-1-i) |
|---|---|---|---|
| 1000 | 0 | 1000 (1000) | 999 (999) |
| 1000 | 500 | 500 (500) | 499 (499) |
| 1000 | 1000 | 0 (0) | 0 (0) |
| 10000 | 0 | 10000 (10000) | 9999 (9999) |
| 10000 | 5000 | 5000 (5000) | 4999 (4999) |
| 10000 | 10000 | 0 (0) | 0 (0) |

### Task 11: Row order against column order, 4096 × 4096

| Traversal | mean of 5 runs (ms) | sum |
|---|---|---|
| row order | 14.35 | 16777216 |
| column order | 122.53 | 16777216 |

C stores arrays in row-major order. Row traversal reads neighbouring addresses and uses every integer of each cache line. Column traversal jumps 16 KB at each step, causing many cache and TLB misses, and is about 7–8 times slower.

### Task 12: Full against triplet form, 100 × 100

| non-zeros | full bytes | triplet bytes | full transpose (us) | triplet transpose (us) | smaller form |
|---|---|---|---|---|---|
| 1% | 40000 | 1212 | 5.24 | 0.56 | triplet |
| 5% | 40000 | 6012 | 8.58 | 0.79 | triplet |
| 10% | 40000 | 12012 | 5.82 | 1.35 | triplet |
| 30% | 40000 | 36012 | 5.94 | 5.93 | triplet |
| 40% | 40000 | 48012 | 5.57 | 8.21 | full |

Memory break-even is about 33.3% non-zeros. Triplet transpose is O(n + t) and full transpose is O(m·n), so triplet time rises with density; the time break-even was near 30%.

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# Question 6: Recursion: Backup Scheduling and Archive Checks

## Implementation (Tasks 1–4)

**rec.c**

~~~~c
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
~~~~

*Output:*

~~~~
fact(5)=120  gcd(48,18)=6  power(2,10)=1024  binary search 42 -> index 4
fib_plain(10)=55 calls=177
fib_memo(10)=55 calls=19
fib_iter(10)=55 steps=10
fact_tail(10,1)=3628800  fact_loop(10)=3628800
~~~~

*Tower of Hanoi, n = 4:*

~~~~
move disk 1: A -> B
move disk 2: A -> C
move disk 1: B -> C
move disk 3: A -> B
move disk 1: C -> A
move disk 2: C -> B
move disk 1: A -> B
move disk 4: A -> C
move disk 1: B -> C
move disk 2: B -> A
move disk 1: C -> A
move disk 3: B -> C
move disk 1: A -> B
move disk 2: A -> C
move disk 1: B -> C
moves=15
~~~~

## Design and Analysis (Tasks 5–8)

### Task 5: Call stack of fact(4) and recursion tree of fib(5)

~~~~
BUILD-UP (stack grows)                 UNWINDING (frames return)
fact(4)  recursive, waits for 4*?      fact(1) returns 1     (base)
  fact(3)  recursive, waits 3*?        fact(2) returns 2*1 = 2
    fact(2)  recursive, waits 2*?      fact(3) returns 3*2 = 6
      fact(1)  BASE CASE               fact(4) returns 4*6 = 24
Calls = 4, maximum depth = 4
~~~~

~~~~
                      f(5)
              /                  \
           f(4)                  f(3)
         /       \              /     \
      f(3)       f(2)        f(2)    f(1)*
     /    \      /   \       /   \
   f(2)  f(1)*  f(1)* f(0)* f(1)* f(0)*
   /  \
 f(1)* f(0)*
* = base case. Total calls = 15 (7 recursive, 8 base).
~~~~

### Task 6: Recurrences

- **Factorial:** T(n) = T(n−1) + c = T(n−2) + 2c = … = T(1) + (n−1)c, so **O(n)**.
- **Hanoi:** T(n) = 2T(n−1) + 1 with T(1) = 1. Expanding: 2^(n−1)·T(1) + 2^(n−2) + … + 1 = **2^n − 1**, so O(2^n).
- **Binary search:** T(n) = T(n/2) + c = T(n/2^k) + kc. With n/2^k = 1, k = log₂n, so **O(log n)**.

### Task 7: Stack space (frame sizes from gcc -O0 -fstack-usage)

|Function|Maximum depth|Frame (B)|Space|
|---|---|---|---|
|fact|n|48|O(n)|
|gcd(a, b)|O(log min(a, b))|32|O(log n)|
|power|log₂n + 2|48|O(log n)|
|bsearch_rec|log₂n + 2|64|O(log n)|
|fib_plain / fib_memo|n|48|O(n) (memo table also O(n))|
|fib_iter, fact_loop|1|16|O(1)|
|hanoi|n + 1|32|O(n)|
|fact_tail, sum_tail at -O0|n|32|O(n)|
|sum_rec|n + 1|32|O(n)|

### Task 8: Recursion against iteration

|Aspect|Recursion|Iteration|
|---|---|---|
|Time|Extra call overhead; may repeat work|Usually faster|
|Space|One frame per level|Usually O(1)|
|Clarity|Natural for Hanoi, trees, divide and conquer|Simple for linear loops|
|Risk|Stack overflow|Loop-condition errors|

**Tail-call optimisation** reuses the current frame when the recursive call is the last action, turning the recursion into a jump. The C standard does not require it: it depends on the compiler, the optimisation level and the code, so correct programs must not rely on it.

## Experimental Investigation (Tasks 9–12)

### Task 9: Fibonacci calls and time per computation

| n | plain calls | plain ms | memo calls | memo ms | iter steps | iter ms |
|---|---|---|---|---|---|---|
| 10 | 177 | 0.00030 | 19 | 0.000232 | 10 | 0.000194 |
| 20 | 21891 | 0.01426 | 39 | 0.000289 | 20 | 0.000199 |
| 30 | 2692537 | 1.56508 | 59 | 0.000471 | 30 | 0.000210 |
| 35 | 29860703 | 17.68000 | 69 | 0.000516 | 35 | 0.000226 |

Theory: plain calls = 2F(n+1) − 1 (177 for n = 10, 29,860,703 for n = 35), about O(1.618^n); memoized calls = 2n − 1; iterative steps = n. The measured counts match exactly. Sub-microsecond times are dominated by measurement overhead.

### Task 10: Tower of Hanoi

| n | moves | 2^n - 1 | match |
|---|---|---|---|
| 1 | 1 | 1 | yes |
| 2 | 3 | 3 | yes |
| 3 | 7 | 7 | yes |
| 4 | 15 | 15 | yes |
| 5 | 31 | 31 | yes |
| 6 | 63 | 63 | yes |
| 7 | 127 | 127 | yes |
| 8 | 255 | 255 | yes |
| 9 | 511 | 511 | yes |
| 10 | 1023 | 1023 | yes |
| 11 | 2047 | 2047 | yes |
| 12 | 4095 | 4095 | yes |
| 13 | 8191 | 8191 | yes |
| 14 | 16383 | 16383 | yes |
| 15 | 32767 | 32767 | yes |
| 16 | 65535 | 65535 | yes |
| 17 | 131071 | 131071 | yes |
| 18 | 262143 | 262143 | yes |
| 19 | 524287 | 524287 | yes |
| 20 | 1048575 | 1048575 | yes |

n = 25: 33554431 moves in 74.3 ms

### Task 11: Depth before failure (stack limit 8 MB)

| n | sum_rec -O0 | sum_tail -O0 | sum_tail -O2 |
|---|---|---|---|
| 10000 | OK | OK | OK |
| 100000 | OK | OK | OK |
| 500000 | crash (segfault) | crash (segfault) | OK |
| 1000000 | crash (segfault) | crash (segfault) | OK |

At -O0 each level keeps a frame, so both versions overflow between 100,000 and 500,000 levels (8 MB / 32 B ≈ 262,000). At -O2 gcc turned the tail call into a loop, so the depth no longer grows.

### Task 12: Boundary tests

*Output:*

~~~~
fact(0)=1
fact(1)=1
fact(20)=2432902008176640000
fact(21)=0 (0 = overflow reported)
gcd(0,0)=0
gcd(0,5)=5
power(2,0)=1
power(2,-3)=0.125
absent key 9 -> -1
empty array -> -1
~~~~

`fact(21)` exceeds the 64-bit unsigned range, so the function returns 0 as an overflow signal. gcd(0, 0) returns 0 by convention. A negative exponent returns the reciprocal.

```{=openxml}
<w:p><w:r><w:br w:type="page"/></w:r></w:p>
```

# Question 7: Performance Analysis and Measurement: Exam Result Lookup

## Implementation (Tasks 1–4)

**perf.c**

~~~~c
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
~~~~

**plot.py**

~~~~python
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
r=[[float(x) for x in l.strip('|\n ').split('|')] for l in open('out/sortt.txt').read().split('\n')[2:] if l]
n,i,s=zip(*r)
plt.figure(figsize=(7,4)); plt.plot(n,i,'o-',label='insertion sort'); plt.plot(n,s,'s-',label='selection sort')
plt.xlabel('n'); plt.ylabel('mean time (ms)'); plt.title('Sorting time on random input'); plt.legend(); plt.grid(True)
plt.tight_layout(); plt.savefig('out/plot.png',dpi=150)
~~~~

### Task 2: Frequency counters

| n | (a) single loop | (b) nested n x n | (c) i \*= 2 | (d) inner to i |
|---|---|---|---|---|
| 10 | 10 | 100 | 4 | 55 |
| 100 | 100 | 10000 | 7 | 5050 |
| 1000 | 1000 | 1000000 | 10 | 500500 |

The timing harness (`search_ns`) repeats until 0.1 s has passed. `fill` generates sorted, reverse-sorted and random inputs.

## Design and Analysis (Tasks 5–8)

### Task 5: Frequency counts (body executions)

|Fragment|T(n)|Order|
|---|---|---|
|(a) single loop|n|Θ(n)|
|(b) nested n × n|n²|Θ(n²)|
|(c) i \*= 2|⌈log₂n⌉|Θ(log n)|
|(d) inner loop to i|n(n+1)/2|Θ(n²)|

### Task 6: Asymptotic notation

- f(n) = O(g(n)) if there are c > 0 and n0 such that 0 ≤ f(n) ≤ c·g(n) for all n ≥ n0.
- f(n) = Ω(g(n)) if 0 ≤ c·g(n) ≤ f(n) for all n ≥ n0.
- f(n) = Θ(g(n)) if c1·g(n) ≤ f(n) ≤ c2·g(n) for all n ≥ n0, with c1, c2 > 0.

**Proof.** For n ≥ 1: 3n² ≤ 3n² + 5n + 2, and 3n² + 5n + 2 ≤ 3n² + 5n² + 2n² = 10n². So with **c1 = 3, c2 = 10, n0 = 1**, 3n² + 5n + 2 = Θ(n²).

### Task 7: Comparisons

|Algorithm|Best (input)|Average|Worst (input)|
|---|---|---|---|
|Linear search|1 (key first)|(n+1)/2|n (key last or absent)|
|Binary search|1 (key at middle)|about log₂n − 1|⌊log₂n⌋ + 1 (deepest or absent key)|
|Insertion sort|n − 1 (sorted)|about n(n−1)/4 + n − H(n)|n(n−1)/2 (reverse sorted)|

Selection sort makes n(n−1)/2 comparisons on every input. H(n) is the n-th harmonic number.

### Task 8: Space complexity

|Algorithm|Input|Auxiliary|Recursion stack|
|---|---|---|---|
|Linear search|O(n)|O(1)|none|
|Binary search (loop)|O(n)|O(1)|none|
|Binary search (recursive)|O(n)|O(1) per frame|O(log n)|
|Insertion sort|O(n)|O(1)|none|
|Selection sort|O(n)|O(1)|none|

**Time–space trade-off:** a hash index of register numbers uses O(n) extra memory to give average O(1) look-up.

| n | linear | binary (loop) | insertion | selection | recursive binary max depth |
|---|---|---|---|---|---|
| 10 | 4 B | 12 B | 12 B | 16 B | 5 |
| 100 | 4 B | 12 B | 12 B | 16 B | 8 |
| 1000 | 4 B | 12 B | 12 B | 16 B | 11 |
| 10000 | 4 B | 12 B | 12 B | 16 B | 15 |
| 100000 | 4 B | 12 B | 12 B | 16 B | 18 |
| 1000000 | 4 B | 12 B | 12 B | 16 B | 21 |

Auxiliary bytes are the scalar local variables (loop indices and temporaries), calculated from `sizeof(int)`; parameters and saved registers are not included.

## Experimental Investigation (Tasks 9–12)

### Task 9: Measured against theoretical comparisons

| n | algorithm | best (measured / theory) | average (measured / theory) | worst (measured / theory) |
|---|---|---|---|---|
| 10 | linear | 1 / 1 | 5.5 / 5.5 | 10 / 10 |
| 10 | binary | 1 / 1 | 2.90 / ~3 | 4 / 4 |
| 10 | insertion | 9 / 9 | 33 / 30 | 45 / 45 |
| 10 | selection | 45 / 45 | 45 / 45 | 45 / 45 |
| 100 | linear | 1 / 1 | 50.5 / 50.5 | 100 / 100 |
| 100 | binary | 1 / 1 | 5.80 / ~6 | 7 / 7 |
| 100 | insertion | 99 / 99 | 2595 / 2570 | 4950 / 4950 |
| 100 | selection | 4950 / 4950 | 4950 / 4950 | 4950 / 4950 |
| 1000 | linear | 1 / 1 | 500.5 / 500.5 | 1000 / 1000 |
| 1000 | binary | 1 / 1 | 8.99 / ~9 | 10 / 10 |
| 1000 | insertion | 999 / 999 | 250237 / 250743 | 499500 / 499500 |
| 1000 | selection | 499500 / 499500 | 499500 / 499500 | 499500 / 499500 |
| 10000 | linear | 1 / 1 | 5000.5 / 5000.5 | 10000 / 10000 |
| 10000 | binary | 1 / 1 | 12.36 / ~13 | 14 / 14 |
| 10000 | insertion | 9999 / 9999 | 25095135 / 25007490 | 49995000 / 49995000 |
| 10000 | selection | 49995000 / 49995000 | 49995000 / 49995000 | 49995000 / 49995000 |

Searches are on a sorted array; linear and binary averages are over all present keys, and worst binary uses an absent key. Insertion average is the mean of 5 random arrays.

### Task 10: Sorting time on random input, mean of 5 runs

| n | insertion sort (ms) | selection sort (ms) |
|---|---|---|
| 5000 | 2.85 | 5.85 |
| 10000 | 14.28 | 21.41 |
| 20000 | 58.47 | 83.55 |
| 40000 | 235.72 | 336.36 |

![Time against n](q7/out/plot.png){width=6in}

Both curves are quadratic. Insertion sort is faster because on average it does about half as many comparisons as selection sort.

### Task 11: Doubling ratios

| algorithm | n | T(n) | T(2n) | ratio | expected |
|---|---|---|---|---|---|
| linear search | 100000 | 31257.8 ns | 61194.7 ns | 1.96 | 2 |
| linear search | 200000 | 60867.6 ns | 130977.5 ns | 2.15 | 2 |
| linear search | 400000 | 137812.5 ns | 266460.0 ns | 1.93 | 2 |
| binary search | 100000 | 18.3 ns | 19.3 ns | 1.05 | about 1 |
| binary search | 200000 | 18.8 ns | 20.8 ns | 1.10 | about 1 |
| binary search | 400000 | 21.0 ns | 23.4 ns | 1.11 | about 1 |
| insertion sort | 10000 | 14.7 ms | 56.9 ms | 3.88 | 4 |
| insertion sort | 20000 | 61.7 ms | 241.9 ms | 3.92 | 4 |

Linear search is close to 2, binary search close to 1 (one extra probe per doubling) and insertion sort close to 4. Small deviations come from cache effects, timer resolution and system noise.

### Task 12: 50,000 records, 20,000 look-ups

| method | preparation (ms) | 20,000 look-ups (ms) | total (ms) | found |
|---|---|---|---|---|
| (a) linear search | 0.00 | 311.12 | 311.12 | 20000 |
| (b) insertion sort + binary | 381.08 | 1.77 | 382.85 | 20000 |
| (c) qsort + binary | 5.26 | 1.76 | 7.03 | 20000 |

**Recommendation: sort once with `qsort`, then use binary search.** It took about 7 ms in total, against about 311 ms for repeated linear search and 383 ms for insertion sort plus binary search. Insertion sort's O(n²) preparation cancels the benefit of fast searching at this size.
