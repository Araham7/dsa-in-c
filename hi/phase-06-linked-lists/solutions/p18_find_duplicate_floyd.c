/* प्रश्न 18: n+1 पूर्णांकों का ऐरे, हर एक 1..n में, ठीक एक मान दोहराया
 *             (शायद कई बार)। उसे O(n) समय, O(1) स्थान में खोजें, ऐरे
 *             बदले बिना।
 * Index i को ऐसा node मानें जिसका "next" a[i] है। Index 0 से शुरू करके (कोई मान
 * 0 की ओर point नहीं करता, क्योंकि मान 1..n हैं), रास्ता cycle में जाना ही है, और
 * cycle का प्रवेश दोहराया मान है (दो indices उसकी ओर point करते हैं)।
 * -> एक implicit linked list पर ठीक Floyd का cycle-start एल्गोरिदम।
 */
#include <assert.h>
#include <stdio.h>
#include "list_util.h"

int find_duplicate(const int *a)
{
    int slow = a[0], fast = a[a[0]];
    while (slow != fast) { slow = a[slow]; fast = a[a[fast]]; }   /* चरण 1: मिलें */
    slow = 0;
    while (slow != fast) { slow = a[slow]; fast = a[fast]; }      /* चरण 2: प्रवेश */
    return slow;
}

int main(void)
{
    int a[] = {1, 3, 4, 2, 2}, b[] = {3, 1, 3, 4, 2};
    assert(find_duplicate(a) == 2 && find_duplicate(b) == 3);
    int r[201];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 200), dup = rnd(1, n), k = 0;
        int copies = rnd(2, n + 1);                      /* डुप्लिकेट 'copies' slots घेरता है */
        for (int v = 1; v <= n && k < n + 1 - copies; v++) if (v != dup && rnd(0, 3)) r[k++] = v;
        while (k < n + 1) r[k++] = dup;                  /* बाकी को डुप्लिकेट से भरें */
        for (int i = n; i > 0; i--) { int j = rnd(0, i); int x = r[i]; r[i] = r[j]; r[j] = x; }
        assert(find_duplicate(r) == dup);
    }
    printf("p18 OK\n");
    return 0;
}
