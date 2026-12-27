/* সমস্যা 21: ভিন্ন অক্ষরের স্ট্রিংয়ের সব বিন্যাস,
 *             lexicographic ক্রমে। "abc" -> abc acb bac bca cab cba
 * আগে অক্ষর sort করো, তারপর used[] পদ্ধতি স্বাভাবিকভাবে
 * lexicographic ক্রম দেয় (প্রতিটি অবস্থানে ছোট অক্ষর আগে চেষ্টা করে)।
 * যাচাই: n!-টি ফল, কঠোরভাবে ঊর্ধ্বমুখী।
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

static char prev[16];
static int count;

void perm(const char *s, int n, char *cur, int pos, int *used)
{
    if (pos == n) {
        cur[n] = '\0';
        if (count) assert(strcmp(prev, cur) < 0);   /* কঠোরভাবে ঊর্ধ্বমুখী */
        strcpy(prev, cur);
        count++;
        return;
    }
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        used[i] = 1; cur[pos] = s[i];
        perm(s, n, cur, pos + 1, used);
        used[i] = 0;
    }
}

static int cmpc(const void *x, const void *y) { return *(const char *)x - *(const char *)y; }

int main(void)
{
    char s[] = "dbac", cur[16];
    int used[16] = {0};
    qsort(s, 4, 1, cmpc);
    perm(s, 4, cur, 0, used);
    assert(count == 24 && strcmp(prev, "dcba") == 0);
    char t[] = "gfedcba";
    qsort(t, 7, 1, cmpc);
    count = 0;
    perm(t, 7, cur, 0, used);
    assert(count == 5040);
    printf("p21 OK\n");
    return 0;
}
