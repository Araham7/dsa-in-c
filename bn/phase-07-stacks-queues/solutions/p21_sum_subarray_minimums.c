/* সমস্যা 21: সব subarray-তে min(subarray)-এর যোগফল, modulo 1e9+7।
 *   [3,1,2,4] -> 3+1+2+4 + 1+1+2 + 1+1 + 1 = 17
 * প্রতিটি a[i]-এর জন্য গোনো, কতগুলো subarray-তে a[i] ন্যূনতম:
 *   left  = আগের STRICTLY ছোট উপাদান পর্যন্ত দূরত্ব
 *   right = পরের ছোট-বা-সমান উপাদান পর্যন্ত দূরত্ব
 *   contribution = a[i] * left * right
 * (এক দিকে strict, অন্য দিকে non-strict, যাতে সমতা একবার গোনা হয়)।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MOD 1000000007LL

long long sum_mins(const int *a, int n)
{
    int left[3000], right[3000], st[3000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && a[st[top - 1]] >= a[i]) top--;       /* আগের strictly ছোট */
        left[i] = top ? i - st[top - 1] : i + 1;
        st[top++] = i;
    }
    top = 0;
    for (int i = n - 1; i >= 0; i--) {
        while (top && a[st[top - 1]] > a[i]) top--;        /* পরের ছোট-বা-সমান */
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
