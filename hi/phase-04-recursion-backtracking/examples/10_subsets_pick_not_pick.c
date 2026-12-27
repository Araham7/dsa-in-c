/*
 * 10_subsets_pick_not_pick.c
 * --------------------------
 * विषय : PICK / NOT-PICK pattern। {a[0..n-1]} का हर उपसमुच्चय बनाएँ।
 *
 * Index i पर हम एक निर्णय लेते हैं: a[i] शामिल करें या नहीं। फिर i + 1 पर जाते हैं।
 * जब i == n, निर्णय एक पूरा उपसमुच्चय बताते हैं -> उसे प्रिंट करें।
 *
 *                      {}
 *              1 लें /  \ 1 छोड़ें
 *                {1}        {}
 *         pick 2 / \     / \
 *           {1,2} {1}  {2}  {}
 *          ...           (2^n पत्तियाँ)
 *
 * समय O(2^n * n): 2^n उपसमुच्चय, हर एक प्रिंट करने में n तक।
 * 'chosen' ऐरे stack की तरह काम करता है: recurse से पहले push, बाद में pop
 * (वह "pop" ही BACKTRACKING चरण है)।
 */

#include <stdio.h>
#include <assert.h>

static int count;

void subsets(const int *a, int n, int i, int *chosen, int k)
{
    if (i == n) {                                 /* सभी निर्णय हो गए */
        printf("{");
        for (int j = 0; j < k; j++) printf(j ? ",%d" : "%d", chosen[j]);
        printf("} ");
        count++;
        return;
    }
    chosen[k] = a[i];                             /* a[i] लें */
    subsets(a, n, i + 1, chosen, k + 1);
    subsets(a, n, i + 1, chosen, k);              /* a[i] मत लें (k अपरिवर्तित = पूर्ववत) */
}

/* वही tree, पर सिर्फ़ वे उपसमुच्चय गिनें जिनका योग target के बराबर है */
int count_sum(const int *a, int n, int i, int target)
{
    if (i == n) return target == 0;
    return count_sum(a, n, i + 1, target - a[i])  /* लें */
         + count_sum(a, n, i + 1, target);        /* मत लें */
}

int main(void)
{
    int a[] = {1, 2, 3}, chosen[3];
    subsets(a, 3, 0, chosen, 0);
    printf("\n%d subsets\n", count);
    assert(count == 8);

    int b[] = {2, 3, 5, 6, 8, 10};
    printf("subsets of {2,3,5,6,8,10} with sum 10: %d\n", count_sum(b, 6, 0, 10));
    assert(count_sum(b, 6, 0, 10) == 3);          /* {2,8} {10} {2,3,5} */
    return 0;
}
