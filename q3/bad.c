#include "stack.h"
int main(void)
{
    Stack *s = st_create();
    s->top = 0;          /* illegal: representation is hidden */
    st_destroy(s);
    return 0;
}
