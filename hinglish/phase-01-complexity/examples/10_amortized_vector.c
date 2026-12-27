/*
 * 10_amortized_vector.c
 * ---------------------
 * Topic : Dynamic array ka AMORTISED analysis (Phase 0, example 14).
 *
 * Jab array bhar jaata hai to hum bada block allocate karke har element COPY karte hain.
 * Hum teen growth policies mein n pushes ke liye kul element copies ginte hain:
 *   +1 se badhao     : copies = 1 + 2 + ... + (n-1) ~ n^2/2  -> har push O(n)
 *   +100 se badhao   : phir bhi ~ n^2 / 200                   -> har push O(n)
 *   x2 se badhao     : copies = 1 + 2 + 4 + ... < 2n          -> har push O(1) (amortised)
 *   x1.5 se badhao   : copies < 3n                            -> ye bhi O(1) amortised
 * Yahan koi asli memory allocate nahi hoti: hum sirf gintiyan simulate karte hain.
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
            copies += size;            /* har element ko naye block mein le jaana */
            cap = grow(cap);
        }
        size++;                        /* khud push */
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
