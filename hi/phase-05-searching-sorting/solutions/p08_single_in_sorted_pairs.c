/* प्रश्न 08: Sorted ऐरे जिसमें हर मान ठीक दो बार आता है एक को छोड़कर।
 *             अकेला वाला O(log n) में खोजें (XOR O(n) होगा)।
 *   [1,1,2,3,3,4,4,8,8] -> 2
 * अकेले तत्व से पहले, जोड़ियाँ सम indices पर शुरू होती हैं (a[2k] == a[2k+1])।
 * उसके बाद, जोड़ियाँ विषम indices पर शुरू होती हैं। जहाँ यह टूटता है उसके लिए binary search:
 *   mid सम बनाएँ; अगर a[mid] == a[mid+1], अकेला दाईं ओर है (lo = mid + 2)
 *   वरना वह mid पर या बाईं ओर है (hi = mid)।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int single(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid % 2 == 1) mid--;                 /* जोड़ी सम index पर शुरू होनी चाहिए */
        if (a[mid] == a[mid + 1]) lo = mid + 2;
        else hi = mid;
    }
    return a[lo];
}

int main(void)
{
    int a[] = {1, 1, 2, 3, 3, 4, 4, 8, 8};
    assert(single(a, 9) == 2);
    for (int t = 0; t < 500; t++) {
        int pairs = sc_rand(0, 40), r[81], n = 0, v = 0;
        int pos = sc_rand(0, pairs), s = 0;
        for (int p = 0; p <= pairs; p++) {
            v += sc_rand(1, 3);
            if (p == pos) { r[n++] = v; s = v; }
            else { r[n++] = v; r[n++] = v; }
        }
        assert(single(r, n) == s);
    }
    printf("p08 OK\n");
    return 0;
}
