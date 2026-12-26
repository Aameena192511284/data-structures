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
