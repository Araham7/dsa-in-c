/* प्रश्न 26: आवृत्ति से sort: ज़्यादा आवृत्ति वाले मान पहले; बराबरी पर
 *             छोटा मान पहले।   [4,6,2,6,4,4,6,1] -> 4 4 4 6 6 6 1 2
 * 1. आवृत्तियाँ गिनें (counting ऐरे, मान 0..1000)
 * 2. ऐसे comparator से sort करें जो आवृत्तियाँ देखता है
 * qsort का कोई "user data" पॉइंटर नहीं, इसलिए comparator file-level तालिका पढ़ता है।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static int freq[1001];

static int by_freq(const void *x, const void *y)
{
    int a = *(const int *)x, b = *(const int *)y;
    if (freq[a] != freq[b]) return freq[b] - freq[a];   /* ज़्यादा आवृत्ति पहले */
    return (a > b) - (a < b);                           /* फिर छोटा मान */
}

void sort_by_freq(int *a, int n)
{
    memset(freq, 0, sizeof freq);
    for (int i = 0; i < n; i++) freq[a[i]]++;
    qsort(a, n, sizeof *a, by_freq);
}

int main(void)
{
    int a[] = {4, 6, 2, 6, 4, 4, 6, 1};
    sort_by_freq(a, 8);
    int e[] = {4, 4, 4, 6, 6, 6, 1, 2};
    for (int i = 0; i < 8; i++) assert(a[i] == e[i]);
    int r[300];
    for (int t = 0; t < 200; t++) {
        int n = sc_rand(1, 300);
        for (int i = 0; i < n; i++) r[i] = sc_rand(0, 20);
        sort_by_freq(r, n);
        for (int i = 1; i < n; i++) {
            assert(freq[r[i - 1]] > freq[r[i]] || (freq[r[i - 1]] == freq[r[i]] && r[i - 1] <= r[i]));
        }
    }
    printf("p26 OK\n");
    return 0;
}
