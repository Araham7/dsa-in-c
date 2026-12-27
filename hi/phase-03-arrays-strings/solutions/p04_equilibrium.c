/* प्रश्न 04: संतुलन (pivot) index: बाएँ के तत्वों का योग == दाएँ का
 *             योग (तत्व ख़ुद शामिल नहीं)। पहला लौटाएँ, या -1।
 *   [1,7,3,6,5,6] -> 3   (1+7+3 = 11 = 5+6)
 * तरीका: कुल योग एक बार; चलते बाएँ योग के साथ चलें:
 *           right = total - left - a[i].   O(n), O(1)
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

int pivot(const int *a, int n)
{
    long long total = 0, left = 0;
    for (int i = 0; i < n; i++) total += a[i];
    for (int i = 0; i < n; i++) {
        if (left == total - left - a[i]) return i;
        left += a[i];
    }
    return -1;
}

int main(void)
{
    int a[] = {1, 7, 3, 6, 5, 6}, b[] = {1, 2, 3}, c[] = {2, 1, -1};
    assert(pivot(a, 6) == 3 && pivot(b, 3) == -1 && pivot(c, 3) == 0);
    int r[60];
    for (int t = 0; t < 2000; t++) {
        int n = rnd_range(1, 60), want = -1;
        for (int i = 0; i < n; i++) r[i] = rnd_range(-3, 3);
        for (int i = 0; i < n && want < 0; i++) {
            long long L = 0, R = 0;
            for (int j = 0; j < i; j++) L += r[j];
            for (int j = i + 1; j < n; j++) R += r[j];
            if (L == R) want = i;
        }
        assert(pivot(r, n) == want);
    }
    printf("p04 OK\n");
    return 0;
}
