/* प्रश्न 34: n-bit Gray code: सभी 2^n संख्याओं का क्रम जिसमें लगातार
 *             संख्याएँ (और आख़िरी/पहली) ठीक एक बिट में अलग हों।
 *   n = 2: 00 01 11 10
 *   सूत्र: g(i) = i ^ (i >> 1)।  व्युत्क्रम: बिटों का prefix-XOR।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

unsigned gray(unsigned i) { return i ^ (i >> 1); }
unsigned gray_inverse(unsigned g) { unsigned i = 0; for (; g; g >>= 1) i ^= g; return i; }

int main(void)
{
    printf("3-bit Gray code: ");
    for (unsigned i = 0; i < 8; i++) printf("%u%u%u ", gray(i) >> 2 & 1, gray(i) >> 1 & 1, gray(i) & 1);
    printf("\n");

    int n = 16;
    unsigned total = 1u << n;
    char *seen = calloc(total, 1);
    if (!seen) return 1;
    for (unsigned i = 0; i < total; i++) {
        unsigned g = gray(i), next = gray((i + 1) % total);
        assert(__builtin_popcount(g ^ next) == 1);   /* एक बिट बदलता है */
        assert(!seen[g]);                            /* हर मान एक बार आता है */
        seen[g] = 1;
        assert(gray_inverse(g) == i);
    }
    free(seen);
    printf("p34 OK\n");
    return 0;
}
