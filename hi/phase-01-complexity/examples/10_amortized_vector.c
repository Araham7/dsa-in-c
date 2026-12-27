/*
 * 10_amortized_vector.c
 * ---------------------
 * विषय : डायनेमिक ऐरे का AMORTISED विश्लेषण (फ़ेज़ 0, उदाहरण 14)।
 *
 * जब ऐरे भर जाता है तो हम बड़ा ब्लॉक आवंटित करके हर एलिमेंट कॉपी करते हैं।
 * हम तीन वृद्धि नीतियों में n push के लिए कुल एलिमेंट कॉपी गिनते हैं:
 *   +1 से बढ़ाएँ     : कॉपी = 1 + 2 + ... + (n-1) ~ n^2/2   -> हर push O(n)
 *   +100 से बढ़ाएँ   : फिर भी ~ n^2 / 200                   -> हर push O(n)
 *   x2 से बढ़ाएँ     : कॉपी = 1 + 2 + 4 + ... < 2n          -> हर push O(1) (amortised)
 *   x1.5 से बढ़ाएँ   : कॉपी < 3n                            -> यह भी O(1) amortised
 * यहाँ कोई असली मेमोरी आवंटित नहीं होती: हम सिर्फ़ गिनती का अनुकरण करते हैं।
 */

#include <stdio.h>

typedef long long (*Grow)(long long cap);

long long grow_plus1(long long cap)   { return cap + 1; }
long long grow_plus100(long long cap) { return cap + 100; }
long long grow_double(long long cap)  { return cap * 2; }
long long grow_1_5(long long cap)     { return cap + cap / 2 + 1; }

long long total_copies(long long n, Grow grow)
{
    long long size = 0, cap = 1, copies = 0;
    for (long long i = 0; i < n; i++) {
        if (size == cap) {
            copies += size;            /* हर एलिमेंट को नए ब्लॉक में ले जाना */
            cap = grow(cap);
        }
        size++;                        /* स्वयं push */
    }
    return copies;
}

int main(void)
{
    const char *names[] = {"+1", "+100", "x2", "x1.5"};
    Grow fns[] = {grow_plus1, grow_plus100, grow_double, grow_1_5};

    printf("%10s", "n");
    for (int k = 0; k < 4; k++) printf("%16s", names[k]);
    printf("\n");
    for (long long n = 1000; n <= 100000; n *= 10) {
        printf("%10lld", n);
        for (int k = 0; k < 4; k++) printf("%16lld", total_copies(n, fns[k]));
        printf("\n");
    }
    printf("\ncopies per push at n = 100000:\n");
    for (int k = 0; k < 4; k++)
        printf("  %-5s : %.2f\n", names[k], (double)total_copies(100000, fns[k]) / 100000);
    return 0;
}
