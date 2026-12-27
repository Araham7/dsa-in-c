/* Example 02: Aam hash functions aur woh keys ko kitna barabar phailaate hain.
 *
 * Hash function key ko number mein badalta hai; index = hash % m ek bucket chunta hai.
 * ACHHA hash keys ko barabar phailaata hai, isliye har bucket ko lagbhag n/m keys milti hain.
 *
 * Integer hashes:
 *   - division:        h(k) = k % m              (m prime chuno, 2 ki power nahi)
 *   - multiplication:  h(k) = (k * A) >> (32-p)  (Knuth, A = 2654435769 = 2^32 / golden ratio)
 *   - mixer (splitmix/murmur finaliser): shifts + xors + multiplies saare bits ko milaate hain
 * String hashes:
 *   - djb2:     h = h*33 + c
 *   - FNV-1a:   h = (h ^ c) * 16777619
 *   - polynomial: h = h*31 + c   (Java yahi use karta hai)
 *
 * Hum "spread" ko chi-square jaise statistic se maapte hain: (bucket - expected)^2 / expected ka jod.
 * Lagbhag m achha hai (random); bahut bada matlab gucchhe.
 *
 * SEEKH jo output mein dikhegi: djb2 aur poly31 m = 64 ke saath BURE dikhte hain.
 * "% 64" lene se sirf sabse neeche ke 6 bits bachte hain, aur h*33+c / h*31+c mein neeche ke bits
 * zyadatar aakhri kuch characters se tay hote hain ("user12" aur "user76" sirf wahin
 * alag hain). Hal: prime m use karo, ya pehle hash ko mixer se nikaalo, ya
 * achhe neeche ke bits wala hash use karo (FNV-1a). Isiliye "power-of-two table + kamzor hash" kaat-ta hai.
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

    /* aisi keys jo sab 64 ke multiples hain - bahut aam pattern (addresses, aligned sizes) */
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
