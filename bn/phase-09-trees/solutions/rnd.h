/* rnd.h - পরীক্ষার জন্য deterministic random সংখ্যা (প্রতিটি machine-এ একই)। */
#ifndef RND_H
#define RND_H
static unsigned long long rnd_state = 0x853C49E6748FEA9BULL;
static inline int rnd(int lo, int hi)
{
    rnd_state ^= rnd_state << 13; rnd_state ^= rnd_state >> 7; rnd_state ^= rnd_state << 17;
    return lo + (int)((rnd_state >> 33) % (unsigned long long)(hi - lo + 1));
}
#endif
