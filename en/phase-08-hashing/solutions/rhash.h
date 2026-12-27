/* rhash.h - polynomial rolling hash of a string with TWO moduli (double hash).
 *
 *   RHash h; rh_build(&h, s, n);        O(n) preprocessing
 *   uint64_t v = rh_get(&h, l, len);    hash of s[l .. l+len-1] in O(1)
 *   rh_free(&h);
 * Both moduli are primes below 2^31, so products fit easily in uint64_t.
 * The two 31-bit hashes are packed into one 64-bit value; a false match needs
 * BOTH to collide at once (about 1 in 4.6 * 10^18).
 */
#ifndef RHASH_H
#define RHASH_H
#include <stdlib.h>
#include <stdint.h>

#define RH_M1 2147483629ULL     /* prime */
#define RH_M2 2147483587ULL     /* prime */
#define RH_B1 131ULL
#define RH_B2 137ULL

typedef struct { uint64_t *h1, *h2, *p1, *p2; int n; } RHash;

static inline void rh_build(RHash *h, const char *s, int n)
{
    h->n = n;
    h->h1 = malloc((n + 1) * sizeof(uint64_t)); h->h2 = malloc((n + 1) * sizeof(uint64_t));
    h->p1 = malloc((n + 1) * sizeof(uint64_t)); h->p2 = malloc((n + 1) * sizeof(uint64_t));
    h->h1[0] = h->h2[0] = 0; h->p1[0] = h->p2[0] = 1;
    for (int i = 0; i < n; i++) {
        uint64_t c = (unsigned char)s[i] + 1;                       /* +1 so that '\0'-like values never hash to 0 */
        h->h1[i + 1] = (h->h1[i] * RH_B1 + c) % RH_M1;               /* prefix hash */
        h->h2[i + 1] = (h->h2[i] * RH_B2 + c) % RH_M2;
        h->p1[i + 1] = h->p1[i] * RH_B1 % RH_M1;                     /* powers of the base */
        h->p2[i + 1] = h->p2[i] * RH_B2 % RH_M2;
    }
}

/* hash(s[l..l+len)) = H[l+len] - H[l] * B^len   (mod M) */
static inline uint64_t rh_get(const RHash *h, int l, int len)
{
    uint64_t a = (h->h1[l + len] + RH_M1 - h->h1[l] * h->p1[len] % RH_M1) % RH_M1;
    uint64_t b = (h->h2[l + len] + RH_M2 - h->h2[l] * h->p2[len] % RH_M2) % RH_M2;
    return a << 32 | b;
}

static inline void rh_free(RHash *h) { free(h->h1); free(h->h2); free(h->p1); free(h->p2); }
#endif
