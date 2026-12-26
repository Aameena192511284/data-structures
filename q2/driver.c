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
