/* प्रश्न 05: n पूर्णांकों का ऐरे, हर एक 1..n में; कुछ दो बार आते हैं, बाकी एक बार।
 *             O(1) अतिरिक्त स्थान इस्तेमाल करके दो बार आने वाले सभी मान खोजें।
 *   [4,3,2,7,8,2,3,1] -> 2 3
 * तरीका (index चिह्नन): मान v index v-1 का "मालिक" है। हर मान v पर जाएँ और
 *   a[v-1] को ऋणात्मक पलटें। अगर वह पहले से ऋणात्मक है, तो v पहले देखा गया था।
 *   abs() इस्तेमाल करें क्योंकि प्रविष्टि पहले पलटी जा चुकी हो सकती है।
 *   अंत में चिह्न वापस करें ताकि कॉलर का ऐरे न बदले।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

int find_duplicates(int *a, int n, int *out)
{
    int k = 0;
    for (int i = 0; i < n; i++) {
        int v = abs(a[i]);
        if (a[v - 1] < 0) out[k++] = v;      /* दूसरी बार */
        else a[v - 1] = -a[v - 1];           /* देखा हुआ चिह्नित करें */
    }
    for (int i = 0; i < n; i++) a[i] = abs(a[i]);   /* वापस करें */
    return k;
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    int a[] = {4, 3, 2, 7, 8, 2, 3, 1}, out[100];
    int k = find_duplicates(a, 8, out);
    qsort(out, k, sizeof(int), cmp);
    assert(k == 2 && out[0] == 2 && out[1] == 3);
    assert(a[0] == 4 && a[7] == 1);           /* इनपुट वापस आ गया */

    int r[100], cnt[101];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 100);
        for (int v = 1; v <= n; v++) cnt[v] = 0;
        for (int i = 0; i < n; i++) {        /* इनपुट बनाएँ: हर मान अधिकतम दो बार */
            int v;
            do v = rnd_range(1, n); while (cnt[v] == 2);
            cnt[v]++; r[i] = v;
        }
        k = find_duplicates(r, n, out);
        int expect = 0;
        for (int v = 1; v <= n; v++) expect += (cnt[v] == 2);
        assert(k == expect);
        for (int i = 0; i < k; i++) assert(cnt[out[i]] == 2);
    }
    printf("p05 OK\n");
    return 0;
}
