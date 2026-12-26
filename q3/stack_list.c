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
