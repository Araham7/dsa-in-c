/* प्रश्न 04: बच्चे ratings के साथ line में खड़े हैं। हर एक को कम से कम 1 candy मिलती है,
 *             और पड़ोसी से ज़्यादा rating वाले बच्चे को उस पड़ोसी से ज़्यादा candy
 *             मिलती है। न्यूनतम कुल candies?
 *   [1, 0, 2] -> 5 (2, 1, 2);   [1, 2, 2] -> 4 (1, 2, 1)
 * दो greedy passes:
 *   बाएँ से दाएँ:  अगर r[i] > r[i-1], c[i] = c[i-1] + 1   (बाएँ पड़ोसियों को satisfy करता है)
 *   दाएँ से बाएँ:  अगर r[i] > r[i+1], c[i] = max(c[i], c[i+1] + 1)
 * "हर ओर सबसे लंबा घटता run" definition से जाँचा:
 *   c[i] = 1 + max(बाएँ से i पर ख़त्म बढ़ता run, दाएँ से)।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long candy(const int *r, int n, int *c)
{
    for (int i = 0; i < n; i++) c[i] = 1;
    for (int i = 1; i < n; i++) if (r[i] > r[i - 1]) c[i] = c[i - 1] + 1;
    for (int i = n - 2; i >= 0; i--) if (r[i] > r[i + 1] && c[i] < c[i + 1] + 1) c[i] = c[i + 1] + 1;
    long long s = 0;
    for (int i = 0; i < n; i++) s += c[i];
    return s;
}

int main(void)
{
    int a[] = {1, 0, 2}, b[] = {1, 2, 2}, c[200];
    assert(candy(a, 3, c) == 5 && candy(b, 3, c) == 4);
    int r[200];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 150);
        for (int i = 0; i < n; i++) r[i] = rnd(0, 8);
        long long want = 0;
        for (int i = 0; i < n; i++) {
            int left = 0, right = 0;
            for (int j = i; j > 0 && r[j] > r[j - 1]; j--) left++;
            for (int j = i; j + 1 < n && r[j] > r[j + 1]; j++) right++;
            want += 1 + (left > right ? left : right);
        }
        assert(candy(r, n, c) == want);
        for (int i = 0; i < n; i++) {                  /* और नियम लागू होते हैं */
            assert(c[i] >= 1);
            if (i && r[i] > r[i - 1]) assert(c[i] > c[i - 1]);
            if (i + 1 < n && r[i] > r[i + 1]) assert(c[i] > c[i + 1]);
        }
    }
    printf("p04 OK\n");
    return 0;
}
