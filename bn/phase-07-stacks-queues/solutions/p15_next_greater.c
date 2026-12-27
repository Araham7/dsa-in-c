/* সমস্যা 15: প্রতিটি উপাদানের ডানে next greater element (না থাকলে
 *             -1) আর বাঁয়ে previous smaller element (না থাকলে -1)।
 * দুটি monotonic-stack pass, প্রতিটি O(n)। O(n^2) brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

void next_greater(const int *a, int n, int *res)
{
    int st[2000], top = 0;
    for (int i = n - 1; i >= 0; i--) {                       /* ডান থেকে স্ক্যান */
        while (top && st[top - 1] <= a[i]) top--;            /* যে মান "greater" হতে পারে না সরাও */
        res[i] = top ? st[top - 1] : -1;
        st[top++] = a[i];
    }
}

void prev_smaller(const int *a, int n, int *res)
{
    int st[2000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && st[top - 1] >= a[i]) top--;
        res[i] = top ? st[top - 1] : -1;
        st[top++] = a[i];
    }
}

int main(void)
{
    int a[2000], g[2000], s[2000];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 300);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 30);
        next_greater(a, n, g);
        prev_smaller(a, n, s);
        for (int i = 0; i < n; i++) {
            int wg = -1, ws = -1;
            for (int j = i + 1; j < n; j++) if (a[j] > a[i]) { wg = a[j]; break; }
            for (int j = i - 1; j >= 0; j--) if (a[j] < a[i]) { ws = a[j]; break; }
            assert(g[i] == wg && s[i] == ws);
        }
    }
    printf("p15 OK\n");
    return 0;
}
