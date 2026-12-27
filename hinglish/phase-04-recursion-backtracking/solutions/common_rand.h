/* common_rand.h - tests mein use hone wala chhota deterministic random generator.
 * (Har machine par same numbers, isliye test failures dohraaye ja sakte hain.)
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
static inline int rnd_range(int lo, int hi)  /* inclusive */
{
    return lo + (int)(rnd() % (unsigned)(hi - lo + 1));
}
#endif
