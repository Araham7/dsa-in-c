/* Problem 29: Player structs ke array ko qsort se sort karo:
 *             score GHATTE kram mein, aur barabar score par naam BADHTE kram mein.
 * Multi-key comparator: pehli key compare karo; sirf barabar ho to agli key.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct { char name[16]; int score; } Player;

int cmp_player(const void *a, const void *b)
{
    const Player *p = a, *q = b;           /* C mein void* apne aap badal jaata hai */
    if (p->score != q->score)
        return (q->score > p->score) - (q->score < p->score);  /* ghatte kram */
    return strcmp(p->name, q->name);                           /* badhte kram  */
}

int main(void)
{
    Player ps[] = { {"rohit", 50}, {"anil", 70}, {"zara", 50}, {"bina", 70}, {"om", 10} };
    int n = sizeof ps / sizeof ps[0];
    qsort(ps, n, sizeof ps[0], cmp_player);
    for (int i = 0; i < n; i++) printf("%-6s %d\n", ps[i].name, ps[i].score);

    const char *expect[] = {"anil", "bina", "rohit", "zara", "om"};
    for (int i = 0; i < n; i++) assert(strcmp(ps[i].name, expect[i]) == 0);
    printf("p29 OK\n");
    return 0;
}
