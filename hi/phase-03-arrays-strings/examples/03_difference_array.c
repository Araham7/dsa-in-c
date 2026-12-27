/*
 * 03_difference_array.c
 * ---------------------
 * विषय : Difference array - कई "a[l..r] में v जोड़ें" अपडेट हर एक O(1) में लगाएँ,
 *         फिर ऐरे को एक बार O(n) में दोबारा बनाएँ। (Prefix sums का उल्टा।)
 *
 *   D[l] += v;  D[r+1] -= v;          चिह्नित करें वृद्धि कहाँ शुरू और कहाँ रुकती है
 *   a[i] = D[0] + D[1] + ... + D[i]   D का prefix sum मान दोबारा बनाता है
 *
 *   n = 6, अपडेट: [1,3] पर +2, [2,5] पर +5
 *   D = [0, 2, 5, 0, -2, 0, -5]      (आकार n+1 ताकि r+1 कभी overflow न हो)
 *   a = [0, 2, 7, 7, 5, 5]
 */

#include <stdio.h>
#include <assert.h>

int main(void)
{
    enum { N = 6 };
    long long D[N + 1] = {0};

    int ups[][3] = { {1, 3, 2}, {2, 5, 5} };       /* {l, r, v} */
    for (int k = 0; k < 2; k++) {
        D[ups[k][0]]     += ups[k][2];
        D[ups[k][1] + 1] -= ups[k][2];
    }

    long long a[N], run = 0;
    for (int i = 0; i < N; i++) { run += D[i]; a[i] = run; }
    printf("result: ");
    for (int i = 0; i < N; i++) printf("%lld ", a[i]);
    printf("\n");

    long long expect[N] = {0, 2, 7, 7, 5, 5};
    for (int i = 0; i < N; i++) assert(a[i] == expect[i]);

    /* आम उपयोग: "हर स्टॉप पर बस में कितने लोग हैं?",
       "हर मिनट कितनी मीटिंग्स overlap करती हैं?" */
    return 0;
}
