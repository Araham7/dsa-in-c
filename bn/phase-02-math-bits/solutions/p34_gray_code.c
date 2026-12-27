/* সমস্যা 34: n-bit Gray code: সব 2^n সংখ্যার ক্রম যেখানে পরপর
 *             সংখ্যা (আর শেষ/প্রথম) ঠিক একটি বিটে আলাদা।
 *   n = 2: 00 01 11 10
 *   সূত্র: g(i) = i ^ (i >> 1)।  বিপরীত: বিটের prefix-XOR।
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
        assert(__builtin_popcount(g ^ next) == 1);   /* একটি বিট বদলায় */
        assert(!seen[g]);                            /* প্রতিটি মান একবার আসে */
        seen[g] = 1;
        assert(gray_inverse(g) == i);
    }
    free(seen);
    printf("p34 OK\n");
    return 0;
}
