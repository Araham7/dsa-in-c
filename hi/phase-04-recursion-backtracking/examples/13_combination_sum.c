/*
 * 13_combination_sum.c
 * --------------------
 * विषय : चलते TARGET और pruning के साथ backtracking।
 *
 * अलग उम्मीदवार, हर एक असीमित बार इस्तेमाल हो सकता है। Target योग वाले सभी
 * संयोजन खोजें।  [2,3,6,7], target 7 -> [2,2,3] [7]
 *
 *   उम्मीदवार c[i] आज़माएँ (i >= start, ताकि संयोजन non-decreasing क्रम में रहें):
 *     अगर c[i] > remaining -> रुकें (उम्मीदवार SORTED हैं, बड़े भी विफल होंगे)
 *     c[i] चुनें, समान i के साथ recurse (पुनः उपयोग अनुमत), un-choose
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static int found;

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

void comb_sum(const int *c, int n, int start, int remaining, int *cur, int size)
{
    if (remaining == 0) {
        printf("[");
        for (int i = 0; i < size; i++) printf(i ? ",%d" : "%d", cur[i]);
        printf("] ");
        found++;
        return;
    }
    for (int i = start; i < n; i++) {
        if (c[i] > remaining) break;                    /* prune: sorted */
        cur[size] = c[i];                               /* चुनें */
        comb_sum(c, n, i, remaining - c[i], cur, size + 1);   /* i, i+1 नहीं: पुनः उपयोग */
    }                                                   /* un-choose = आकार नहीं बढ़ा */
}

int main(void)
{
    int c[] = {7, 3, 2, 6}, cur[64];
    qsort(c, 4, sizeof(int), cmp);
    comb_sum(c, 4, 0, 7, cur, 0);
    printf("\n");
    assert(found == 2);

    int d[] = {2, 3, 5};
    found = 0;
    comb_sum(d, 3, 0, 8, cur, 0);     /* [2,2,2,2] [2,3,3] [3,5] */
    printf("\n");
    assert(found == 3);
    return 0;
}
