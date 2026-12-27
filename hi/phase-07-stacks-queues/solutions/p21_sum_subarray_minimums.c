/* प्रश्न 21: सभी subarrays पर min(subarray) का योग, modulo 1e9+7।
 *   [3,1,2,4] -> 3+1+2+4 + 1+1+2 + 1+1 + 1 = 17
 * हर a[i] के लिए गिनें, कितने subarrays में a[i] न्यूनतम है:
 *   left  = पिछले STRICTLY छोटे तत्व तक की दूरी
 *   right = अगले छोटे-या-बराबर तत्व तक की दूरी
 *   contribution = a[i] * left * right
 * (एक ओर strict, दूसरी ओर non-strict, ताकि बराबरी एक बार गिनी जाए)।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MOD 1000000007LL

long long sum_mins(const int *a, int n)
{
    int left[3000], right[3000], st[3000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && a[st[top - 1]] >= a[i]) top--;       /* पिछला strictly छोटा */
        left[i] = top ? i - st[top - 1] : i + 1;
        st[top++] = i;
    }
    top = 0;
    for (int i = n - 1; i >= 0; i--) {
        while (top && a[st[top - 1]] > a[i]) top--;        /* अगला छोटा-या-बराबर */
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
