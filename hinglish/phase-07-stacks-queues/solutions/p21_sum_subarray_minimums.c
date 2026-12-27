/* Problem 21: SAARE subarrays par min(subarray) ka jod, modulo 1e9+7.
 *   [3,1,2,4] -> 3+1+2+4 + 1+1+2 + 1+1 + 1 = 17
 * Har a[i] ke liye gino, kitne subarrays mein a[i] minimum hai:
 *   left  = pichhle STRICTLY chhote element tak ki doori
 *   right = agle chhote-YA-BARABAR element tak ki doori
 *   contribution = a[i] * left * right
 * (ek taraf strict, doosri taraf non-strict, taaki barabari ek baar gini jaaye).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MOD 1000000007LL

long long sum_mins(const int *a, int n)
{
    int left[3000], right[3000], st[3000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && a[st[top - 1]] >= a[i]) top--;       /* pichhla strictly chhota */
        left[i] = top ? i - st[top - 1] : i + 1;
        st[top++] = i;
    }
    top = 0;
    for (int i = n - 1; i >= 0; i--) {
        while (top && a[st[top - 1]] > a[i]) top--;        /* agla chhota-ya-barabar */
        right[i] = top ? st[top - 1] - i : n - i;
        st[top++] = i;
    }
    long long s = 0;
    for (int i = 0; i < n; i++) s = (s + (long long)a[i] * left[i] % MOD * right[i]) % MOD;
    return s;
}

int main(void)
{
    int a[] = {3, 1, 2, 4};
    assert(sum_mins(a, 4) == 17);
    int b[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 300);
        for (int i = 0; i < n; i++) b[i] = rnd(1, 20);
        long long want = 0;
        for (int i = 0; i < n; i++) { int mn = b[i]; for (int j = i; j < n; j++) { if (b[j] < mn) mn = b[j]; want += mn; } }
        assert(sum_mins(b, n) == want % MOD);
    }
    printf("p21 OK\n");
    return 0;
}
