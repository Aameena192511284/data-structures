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
