/*
 * 10_majority_vote.c
 * ------------------
 * Topic : Boyer-Moore majority vote - n/2 se ZYADA baar aane wala element
 *         O(n) time aur O(1) space mein dhoondho.
 *
 * Ise ek ladaai samjho: majority ka har element ek doosre element ko "cancel" karta
 * hai. Kyunki majority aadhe se zyada hai, woh bach jaati hai.
 *   candidate, count = none, 0
 *   for x: if count == 0 -> candidate = x
 *          count += (x == candidate) ? 1 : -1
 * Bachne wala hi AKELA sambhav majority hai; doosra pass ise pakka karta hai
 * (zaroori jab majority maujood na bhi ho sakti ho).
 *
 *   [2 2 1 1 1 2 2]
 *   2:c=1  2:c=2  1:c=1  1:c=0  1:cand=1 c=1  2:c=0  2:cand=2 c=1  -> 2 (4/7 baar aata hai)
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
    int freq = 0;                         /* jaanch pass */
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
