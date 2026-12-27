/* उदाहरण 17: MAJORITY element (n/2 से ज़्यादा बार आता है) - तीन तरीके।
 *   (a) divide and conquer: पूरे का majority कम से कम एक आधे का majority
 *       होना चाहिए; पूरी range में दोनों candidates गिनें। O(n log n)।
 *   (b) BOYER-MOORE voting: एक candidate और counter रखें; बराबर तत्व +1,
 *       अलग -1, counter 0 -> नया candidate। अलग तत्वों की जोड़ियाँ
 *       cancel होती हैं, और majority पूरी तरह cancel नहीं हो सकता। O(n), O(1) मेमोरी।
 *       फिर दूसरे pass से VERIFY करें (हो सकता है कोई majority न हो)।
 *   (c) hash/sort - सीधा तरीका, जाँच के लिए।
 * असल ज़िंदगी: एक single tally से गिना election (Boyer-Moore), या sensor
 * fusion: तीन redundant sensors, वह मान लें जिस पर कम से कम दो सहमत हों।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

static int count(const int *a, int lo, int hi, int x) { int c = 0; for (int i = lo; i <= hi; i++) c += a[i] == x; return c; }

/* a[lo..hi] का majority लौटाता है या न हो तो -1 (मान >= 0 हैं) */
int maj_dc(const int *a, int lo, int hi)
{
    if (lo == hi) return a[lo];
    int mid = (lo + hi) / 2, l = maj_dc(a, lo, mid), r = maj_dc(a, mid + 1, hi);
    int need = (hi - lo + 1) / 2;
    if (l >= 0 && count(a, lo, hi, l) > need) return l;
    if (r >= 0 && count(a, lo, hi, r) > need) return r;
    return -1;
}

int maj_boyer_moore(const int *a, int n)
{
    int cand = -1, c = 0;
    for (int i = 0; i < n; i++) {
        if (c == 0) { cand = a[i]; c = 1; }
        else c += a[i] == cand ? 1 : -1;
    }
    return count(a, 0, n - 1, cand) > n / 2 ? cand : -1;   /* verify करें */
}

int main(void)
{
    int a[] = {2, 2, 1, 1, 1, 2, 2};
    assert(maj_dc(a, 0, 6) == 2 && maj_boyer_moore(a, 7) == 2);
    int x[1000];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 1000), v = rnd(0, 5);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 1) ? v : rnd(0, 5);   /* अक्सर majority, कभी-कभी नहीं */
        int want = -1, c[6] = {0};
        for (int i = 0; i < n; i++) c[x[i]]++;
        for (int k = 0; k < 6; k++) if (c[k] > n / 2) want = k;
        assert(maj_dc(x, 0, n - 1) == want && maj_boyer_moore(x, n) == want);
    }
    printf("majority element OK\n");
    return 0;
}
