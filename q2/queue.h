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
