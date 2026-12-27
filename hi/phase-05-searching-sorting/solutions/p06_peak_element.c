/* प्रश्न 06: Peak खोजें: index i जिसमें a[i] अपने पड़ोसियों से बड़ा हो (ऐरे के
 *             बाहर -infinity गिना जाता है)। पास के मान अलग हैं।
 *   [1,2,3,1] -> 2,   [1,2,1,3,5,6,4] -> 1 या 5
 * अगर a[mid] < a[mid+1], हम चढ़ाई पर चल रहे हैं: दाईं ओर peak होना चाहिए
 * (ढलान को कहीं नीचे आना ही है, या ऐरे ख़त्म होता है)। वरना एक mid पर
 * या बाईं ओर है। O(log n)।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int find_peak(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < a[mid + 1]) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

static int is_peak(const int *a, int n, int i)
{
    return (i == 0 || a[i] > a[i - 1]) && (i == n - 1 || a[i] > a[i + 1]);
}

int main(void)
{
    int a[] = {1, 2, 3, 1};
    assert(find_peak(a, 4) == 2);
    int r[200];
    for (int t = 0; t < 1000; t++) {
        int n = sc_rand(1, 200);
        r[0] = sc_rand(0, 100);
        for (int i = 1; i < n; i++) { do r[i] = sc_rand(0, 100); while (r[i] == r[i - 1]); }
        assert(is_peak(r, n, find_peak(r, n)));
    }
    printf("p06 OK\n");
    return 0;
}
