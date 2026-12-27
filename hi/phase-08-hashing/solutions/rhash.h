/* rhash.h - दो moduli (double hash) के साथ स्ट्रिंग का polynomial rolling hash।
 *
 *   RHash h; rh_build(&h, s, n);        O(n) preprocessing
 *   uint64_t v = rh_get(&h, l, len);    O(1) में s[l .. l+len-1] का hash
 *   rh_free(&h);
 * दोनों moduli 2^31 से छोटे primes हैं, इसलिए products आसानी से uint64_t में fit होते हैं।
 * दो 31-bit hashes एक 64-bit मान में pack होते हैं; झूठे मेल के लिए
 * दोनों का एक साथ टकराना ज़रूरी है (लगभग 4.6 * 10^18 में 1)।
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
        uint64_t c = (unsigned char)s[i] + 1;                       /* +1 ताकि '\0' जैसे मान कभी 0 पर hash न हों */
        h->h1[i + 1] = (h->h1[i] * RH_B1 + c) % RH_M1;               /* prefix hash */
        h->h2[i + 1] = (h->h2[i] * RH_B2 + c) % RH_M2;
        h->p1[i + 1] = h->p1[i] * RH_B1 % RH_M1;                     /* base की घातें */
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
