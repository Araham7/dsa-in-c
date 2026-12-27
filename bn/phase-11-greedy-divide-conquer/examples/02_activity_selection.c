/* উদাহরণ 02: ACTIVITY SELECTION - পাঠ্যবইয়ের greedy।
 *
 * [start, end)-এর n-টি activity। Overlap না করা সর্বোচ্চ সংখ্যা বাছো।
 * Greedy: END time অনুযায়ী sort করো; activity নাও যদি তা আগের নেওয়াটির end-এ
 * বা পরে শুরু হয়।
 * কেন সঠিক (exchange argument): যে activity আগে শেষ হয় সেটি বাকিদের জন্য
 * সবচেয়ে বেশি জায়গা রাখে। যেকোনো optimal উত্তর তার প্রথম activity-কে
 * সবচেয়ে আগে শেষ হওয়াটির সাথে কিছু না হারিয়ে SWAP করতে পারে।
 * ভুল greedy নিয়ম (চেষ্টা করো!): সবচেয়ে আগের START, ক্ষুদ্রতম duration, সবচেয়ে কম overlap।
 * বাস্তব জীবন: একটি seminar hall-এ সর্বোচ্চ বক্তৃতা book করা।
 * সব subset-এ brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int s, e; } Act;
static int by_end(const void *a, const void *b) { return ((const Act *)a)->e - ((const Act *)b)->e; }
static int by_start(const void *a, const void *b) { return ((const Act *)a)->s - ((const Act *)b)->s; }
static int by_len(const void *a, const void *b) { const Act *x = a, *y = b; return (x->e - x->s) - (y->e - y->s); }

/* আসল অ্যালগরিদম: end অনুযায়ী sort, এক pass */
static int select_by_end(Act *a, int n)
{
    qsort(a, n, sizeof(Act), by_end);
    int count = 0, last_end = -1;
    for (int i = 0; i < n; i++) if (a[i].s >= last_end) { count++; last_end = a[i].e; }
    return count;
}

/* তুলনার জন্য একটি GENERAL greedy: activity দেওয়া ক্রমে দেখো, একটি নাও
 * যদি তা এ পর্যন্ত নেওয়া কিছুর সাথে overlap না করে। শুধু "end অনুযায়ী" ক্রম নিশ্চিত optimal। */
static int greedy(Act *a, int n, int (*cmp)(const void *, const void *))
{
    qsort(a, n, sizeof(Act), cmp);
    Act taken[16];
    int k = 0;
    for (int i = 0; i < n; i++) {
        int ok = 1;
        for (int j = 0; j < k; j++) if (a[i].s < taken[j].e && taken[j].s < a[i].e) { ok = 0; break; }
        if (ok) taken[k++] = a[i];
    }
    return k;
}

static int brute(const Act *a, int n)
{
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int ok = 1, cnt = 0;
        for (int i = 0; i < n && ok; i++) if (mask >> i & 1) {
            cnt++;
            for (int j = i + 1; j < n; j++) if ((mask >> j & 1) && a[i].s < a[j].e && a[j].s < a[i].e) { ok = 0; break; }
        }
        if (ok && cnt > best) best = cnt;
    }
    return best;
}

int main(void)
{
    Act talks[] = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}};
    printf("max talks in one hall: %d\n", select_by_end(talks, 11));
    assert(select_by_end(talks, 11) == 4);

    Act a[14], b[14];
    int start_fails = 0, len_fails = 0;
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 13);
        for (int i = 0; i < n; i++) { a[i].s = rnd(0, 20); a[i].e = a[i].s + rnd(1, 8); }
        int want = brute(a, n);
        for (int i = 0; i < n; i++) b[i] = a[i];
        assert(select_by_end(b, n) == want);
        for (int i = 0; i < n; i++) b[i] = a[i];
        assert(greedy(b, n, by_end) == want);
        for (int i = 0; i < n; i++) b[i] = a[i];
        start_fails += greedy(b, n, by_start) != want;
        for (int i = 0; i < n; i++) b[i] = a[i];
        len_fails += greedy(b, n, by_len) != want;
    }
    printf("earliest-END greedy: always optimal. earliest-START wrong in %d cases, shortest-FIRST wrong in %d cases (of 2000)\n", start_fails, len_fails);
    return 0;
}
