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
