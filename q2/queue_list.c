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
