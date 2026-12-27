/* সমস্যা 18: n+1টি পূর্ণসংখ্যার অ্যারে, প্রতিটি 1..n-এ, ঠিক একটি মান পুনরাবৃত্ত
 *             (হয়তো বহুবার)। O(n) সময়, O(1) জায়গায় খোঁজো, অ্যারে
 *             না বদলে।
 * Index i-কে এমন node ধরো যার "next" a[i]। Index 0 থেকে শুরু করে (কোনো মান
 * 0-কে নির্দেশ করে না, কারণ মান 1..n), পথ cycle-এ ঢুকবেই, আর
 * cycle-এর প্রবেশপথ হলো পুনরাবৃত্ত মান (দুটি index তাকে নির্দেশ করে)।
 * -> একটি implicit linked list-এ ঠিক Floyd-এর cycle-start অ্যালগরিদম।
 */
#include <assert.h>
#include <stdio.h>
#include "list_util.h"

int find_duplicate(const int *a)
{
    int slow = a[0], fast = a[a[0]];
    while (slow != fast) { slow = a[slow]; fast = a[a[fast]]; }   /* ধাপ 1: মেলো */
    slow = 0;
    while (slow != fast) { slow = a[slow]; fast = a[fast]; }      /* ধাপ 2: প্রবেশপথ */
    return slow;
}

int main(void)
{
    int a[] = {1, 3, 4, 2, 2}, b[] = {3, 1, 3, 4, 2};
    assert(find_duplicate(a) == 2 && find_duplicate(b) == 3);
    int r[201];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 200), dup = rnd(1, n), k = 0;
        int copies = rnd(2, n + 1);                      /* ডুপ্লিকেট 'copies'-টি slot দখল করে */
        for (int v = 1; v <= n && k < n + 1 - copies; v++) if (v != dup && rnd(0, 3)) r[k++] = v;
        while (k < n + 1) r[k++] = dup;                  /* বাকিটা ডুপ্লিকেট দিয়ে ভরো */
        for (int i = n; i > 0; i--) { int j = rnd(0, i); int x = r[i]; r[i] = r[j]; r[j] = x; }
        assert(find_duplicate(r) == dup);
    }
    printf("p18 OK\n");
    return 0;
}
