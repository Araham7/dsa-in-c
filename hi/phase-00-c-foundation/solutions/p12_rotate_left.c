/* प्रश्न 12: ऐरे को k स्थान बाईं ओर घुमाएँ।
 *             [1 2 3 4 5], k=2  ->  [3 4 5 1 2]
 *
 * तरीका (Reversal एल्गोरिदम, O(n) समय, O(1) अतिरिक्त जगह):
 *   1. पहले k उलटें          [2 1 | 3 4 5]
 *   2. बाक़ी उलटें            [2 1 | 5 4 3]
 *   3. पूरा ऐरे उलटें         [3 4 5 1 2]   हो गया!
 * k >= n को k %= n से सँभालें।
 */
#include <stdio.h>
#include <assert.h>

static void reverse_range(int *a, int lo, int hi)   /* दोनों सिरों समेत रेंज */
{
    while (lo < hi) {
        int t = a[lo];
        a[lo++] = a[hi];
        a[hi--] = t;
    }
}

void rotate_left(int *a, int n, int k)
{
    if (n == 0) return;
    k %= n;                         /* n से घुमाना 0 के बराबर है */
    if (k == 0) return;
    reverse_range(a, 0, k - 1);
    reverse_range(a, k, n - 1);
    reverse_range(a, 0, n - 1);
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    rotate_left(a, 5, 2);
    int e1[] = {3, 4, 5, 1, 2};
    for (int i = 0; i < 5; i++) assert(a[i] == e1[i]);

    int b[] = {1, 2, 3};
    rotate_left(b, 3, 7);           /* 7 % 3 = 1 */
    assert(b[0] == 2 && b[1] == 3 && b[2] == 1);
    printf("p12 OK\n");
    return 0;
}
