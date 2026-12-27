/* प्रश्न 11: सबसे ज़्यादा पानी वाला container। x = i पर ऊँचाई h[i] की रेखाएँ।
 *   दो रेखाएँ चुनें; पानी = min(h[l], h[r]) * (r - l)। अधिकतम करें।
 *   [1,8,6,2,5,4,8,3,7] -> 49 (1 और 8 पर रेखाएँ: min(8,7) * 7)
 * सिरों से two pointers। हमेशा छोटी रेखा को अंदर हिलाएँ:
 *   छोटी रेखा को एक ओर रखकर क्षेत्रफल उसे रखने पर सिर्फ़ बिगड़ सकता है
 *   (चौड़ाई घटती है और ऊँचाई उस छोटी रेखा से सीमित है), इसलिए उसे छोड़ें।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long max_area(const int *h, int n)
{
    int l = 0, r = n - 1;
    long long best = 0;
    while (l < r) {
        int hh = h[l] < h[r] ? h[l] : h[r];
        long long area = (long long)hh * (r - l);
        if (area > best) best = area;
        if (h[l] < h[r]) l++; else r--;
    }
    return best;
}

int main(void)
{
    int h[] = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    assert(max_area(h, 9) == 49);
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(2, 300);
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 1000);
        long long b = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            long long a = (long long)(r[i] < r[j] ? r[i] : r[j]) * (j - i);
            if (a > b) b = a;
        }
        assert(max_area(r, n) == b);
    }
    printf("p11 OK\n");
    return 0;
}
