/*
 * 15_bitset.c
 * -----------
 * বিষয় : একটি বিটসেট - N-টি true/false ফ্ল্যাগ N/8 বাইটে রাখা, প্রতি শব্দে 64টি।
 *
 *   ফ্ল্যাগ i থাকে শব্দ i / 64 (= i >> 6)-এ, বিট i % 64 (= i & 63)-এ
 *
 * 10^8 পর্যন্ত sieve-এ char অ্যারে হিসেবে 100 MB লাগে, কিন্তু বিটসেটে মাত্র 12.5 MB।
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

typedef struct {
    uint64_t *words;
    size_t nbits;
} Bitset;

int bs_init(Bitset *b, size_t nbits)
{
    b->nbits = nbits;
    b->words = calloc((nbits + 63) / 64, sizeof(uint64_t));   /* ওপরের দিকে গোল করো */
    return b->words != NULL;
}
void bs_set(Bitset *b, size_t i)          { b->words[i >> 6] |=  (1ULL << (i & 63)); }
void bs_clear(Bitset *b, size_t i)        { b->words[i >> 6] &= ~(1ULL << (i & 63)); }
int  bs_test(const Bitset *b, size_t i)   { return (b->words[i >> 6] >> (i & 63)) & 1; }
size_t bs_count(const Bitset *b)
{
    size_t c = 0, nw = (b->nbits + 63) / 64;
    for (size_t w = 0; w < nw; w++) c += __builtin_popcountll(b->words[w]);
    return c;
}
void bs_free(Bitset *b) { free(b->words); b->words = NULL; }

int main(void)
{
    size_t N = 10000000;
    Bitset composite;
    if (!bs_init(&composite, N + 1)) return 1;
    bs_set(&composite, 0);
    bs_set(&composite, 1);
    for (size_t p = 2; p * p <= N; p++)
        if (!bs_test(&composite, p))
            for (size_t m = p * p; m <= N; m += p) bs_set(&composite, m);

    size_t primes = (N + 1) - bs_count(&composite);
    printf("primes <= %zu: %zu using %zu KB of flags\n", N, primes, ((N + 64) / 64) * 8 / 1024);
    assert(primes == 664579);

    bs_clear(&composite, 4);
    assert(!bs_test(&composite, 4));
    bs_free(&composite);
    return 0;
}
