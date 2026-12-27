/*
 * 10_majority_vote.c
 * ------------------
 * विषय : Boyer-Moore बहुमत वोट - n/2 से ज़्यादा बार आने वाला तत्व
 *         O(n) समय और O(1) स्थान में खोजें।
 *
 * इसे एक लड़ाई समझें: बहुमत का हर तत्व एक दूसरे तत्व को "रद्द" करता
 * है। क्योंकि बहुमत आधे से ज़्यादा है, वह बच जाता है।
 *   candidate, count = none, 0
 *   for x: if count == 0 -> candidate = x
 *          count += (x == candidate) ? 1 : -1
 * बचने वाला ही एकमात्र संभव बहुमत है; दूसरा पास इसे पक्का करता है
 * (ज़रूरी जब बहुमत मौजूद न भी हो सकता हो)।
 *
 *   [2 2 1 1 1 2 2]
 *   2:c=1  2:c=2  1:c=1  1:c=0  1:cand=1 c=1  2:c=0  2:cand=2 c=1  -> 2 (4/7 बार आता है)
 */

#include <stdio.h>
#include <assert.h>

int majority(const int *a, int n, int *out)
{
    int cand = 0, count = 0;
    for (int i = 0; i < n; i++) {
        if (count == 0) cand = a[i];
        count += (a[i] == cand) ? 1 : -1;
    }
    int freq = 0;                         /* जाँच पास */
    for (int i = 0; i < n; i++) freq += (a[i] == cand);
    if (freq * 2 > n) { *out = cand; return 1; }
    return 0;
}

int main(void)
{
    int m;
    int a[] = {2, 2, 1, 1, 1, 2, 2};
    assert(majority(a, 7, &m) && m == 2);
    printf("majority of [2 2 1 1 1 2 2] = %d\n", m);

    int b[] = {1, 2, 3, 1, 2};
    assert(!majority(b, 5, &m));
    printf("[1 2 3 1 2] has no majority\n");
    return 0;
}
