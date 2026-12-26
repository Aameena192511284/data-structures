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
