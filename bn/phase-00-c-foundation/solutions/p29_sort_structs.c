/* সমস্যা 29: Player struct-এর অ্যারে qsort দিয়ে সর্ট করো:
 *             স্কোর অধঃক্রমে, আর সমান স্কোরে নাম ঊর্ধ্বক্রমে।
 * একাধিক কী-এর কম্পারেটর: প্রথম কী তুলনা করো; সমান হলে তবেই পরেরটা।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct { char name[16]; int score; } Player;

int cmp_player(const void *a, const void *b)
{
    const Player *p = a, *q = b;           /* C-তে void* নিজে থেকেই রূপান্তরিত হয় */
    if (p->score != q->score)
        return (q->score > p->score) - (q->score < p->score);  /* অধঃক্রম */
    return strcmp(p->name, q->name);                           /* ঊর্ধ্বক্রম  */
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
