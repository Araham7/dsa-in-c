/* common_rand.h - परीक्षणों में इस्तेमाल होने वाला छोटा निश्चयात्मक random generator।
 * (हर मशीन पर समान संख्याएँ, इसलिए परीक्षण विफलताएँ दोहराई जा सकती हैं।)
 */
#ifndef COMMON_RAND_H
#define COMMON_RAND_H
static unsigned long long rng_state = 88172645463325252ULL;
static inline unsigned rnd(void)              /* xorshift64 */
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return (unsigned)(rng_state >> 32);
}
static inline int rnd_range(int lo, int hi)  /* दोनों सिरे शामिल */
{
    return lo + (int)(rnd() % (unsigned)(hi - lo + 1));
}
#endif
