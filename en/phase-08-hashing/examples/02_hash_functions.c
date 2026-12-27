/* Example 02: Common hash functions and how evenly they spread keys.
 *
 * A hash function turns a key into a number; index = hash % m picks a bucket.
 * A GOOD hash spreads keys evenly, so every bucket gets about n/m keys.
 *
 * Integer hashes:
 *   - division:        h(k) = k % m              (choose m prime, not a power of 2)
 *   - multiplication:  h(k) = (k * A) >> (32-p)  (Knuth, A = 2654435769 = 2^32 / golden ratio)
 *   - mixer (splitmix/murmur finaliser): shifts + xors + multiplies all bits together
 * String hashes:
 *   - djb2:     h = h*33 + c
 *   - FNV-1a:   h = (h ^ c) * 16777619
 *   - polynomial: h = h*31 + c   (what Java uses)
 *
 * We measure "spread" with the chi-square-like statistic: sum of (bucket - expected)^2 / expected.
 * About m is good (random); much bigger means clumping.
 *
 * LESSON you will see in the output: djb2 and poly31 look BAD with m = 64. Taking
 * "% 64" keeps only the lowest 6 bits, and in h*33+c / h*31+c the low bits are
 * decided mostly by the last few characters ("user12" and "user76" differ only
 * there). Fixes: use a prime m, or run the hash through a mixer first, or use a
 * hash with good low bits (FNV-1a). This is why "power-of-two table + weak hash" bites.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

uint32_t h_div(uint32_t k, uint32_t m) { return k % m; }
uint32_t h_mul(uint32_t k, int p) { return (uint32_t)(k * 2654435769u) >> (32 - p); }   /* m = 2^p buckets */
uint32_t h_mix(uint32_t x)                                                              /* murmur3 finaliser */
{
    x ^= x >> 16; x *= 0x85ebca6bu;
    x ^= x >> 13; x *= 0xc2b2ae35u;
    x ^= x >> 16;
    return x;
}
uint32_t djb2(const char *s) { uint32_t h = 5381; while (*s) h = h * 33 + (unsigned char)*s++; return h; }
uint32_t fnv1a(const char *s) { uint32_t h = 2166136261u; while (*s) { h ^= (unsigned char)*s++; h *= 16777619u; } return h; }
uint32_t poly31(const char *s) { uint32_t h = 0; while (*s) h = h * 31 + (unsigned char)*s++; return h; }

static double spread(const int *bucket, int m, int n)
{
    double e = (double)n / m, s = 0;
    for (int i = 0; i < m; i++) s += (bucket[i] - e) * (bucket[i] - e) / e;
    return s;
}

int main(void)
{
    enum { M = 64, N = 6400 };
    int b[M];

    /* keys that are all multiples of 64 - a very common pattern (addresses, aligned sizes) */
    memset(b, 0, sizeof b); for (uint32_t i = 0; i < N; i++) b[h_div(i * 64, M)]++;
    printf("k%%64 on multiples of 64       : spread %10.1f  (all keys in bucket 0!)\n", spread(b, M, N));
    memset(b, 0, sizeof b); for (uint32_t i = 0; i < N; i++) b[h_div(i * 64, 61)]++;
    printf("k%%61 (prime) on same keys     : spread %10.1f\n", spread(b, 61, N));
    memset(b, 0, sizeof b); for (uint32_t i = 0; i < N; i++) b[h_mul(i * 64, 6)]++;
    printf("Knuth multiplicative          : spread %10.1f\n", spread(b, M, N));
    memset(b, 0, sizeof b); for (uint32_t i = 0; i < N; i++) b[h_mix(i * 64) % M]++;
    printf("murmur finaliser              : spread %10.1f\n", spread(b, M, N));

    /* string keys: "user0", "user1", ... */
    char key[32];
    uint32_t (*fs[])(const char *) = {djb2, fnv1a, poly31};
    const char *names[] = {"djb2", "FNV-1a", "poly31"};
    for (int f = 0; f < 3; f++) {
        memset(b, 0, sizeof b);
        for (int i = 0; i < N; i++) { snprintf(key, sizeof key, "user%d", i); b[fs[f](key) % M]++; }
        printf("%-6s on \"user0..user6399\": spread %10.1f\n", names[f], spread(b, M, N));
    }
    memset(b, 0, sizeof b);
    for (int i = 0; i < N; i++) { snprintf(key, sizeof key, "user%d", i); b[djb2(key) % 61]++; }
    printf("djb2 %% 61 (prime m)         : spread %10.1f  (compare with 61)\n", spread(b, 61, N));
    memset(b, 0, sizeof b);
    for (int i = 0; i < N; i++) { snprintf(key, sizeof key, "user%d", i); b[h_mix(djb2(key)) % M]++; }
    printf("mix(djb2) %% 64              : spread %10.1f\n", spread(b, M, N));
    printf("(a random hash gives spread about %d)\n", M);
    return 0;
}
