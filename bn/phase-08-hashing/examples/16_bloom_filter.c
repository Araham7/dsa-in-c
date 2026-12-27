/* উদাহরণ 16: BLOOM FILTER - একটি ছোট probabilistic set।
 *
 * m bit-এর bit অ্যারে আর k-টি hash function। add(x): bit h1(x)..hk(x) set করো।
 * maybe_contains(x): true শুধু সব k-টি bit set থাকলে।
 *   - "না"  সবসময় সঠিক (false negative নেই)
 *   - "হ্যাঁ" ভুল হতে পারে (false positive), সম্ভাবনা প্রায় (1 - e^(-k n / m))^k
 * Key রাখার চেয়ে অনেক কম মেমরি ব্যবহার করে। Delete করতে পারে না (counting Bloom filter পারে)।
 * বাস্তব জীবন: একজন bouncer যে প্রতিটি নিষিদ্ধ ব্যক্তির জন্য শুধু "লম্বা, লাল শার্ট" মনে রাখে -
 * মিলে যাওয়া নির্দোষকে আটকাতে পারে, কিন্তু কখনো নিষিদ্ধকে ঢুকতে দেয় না।
 * Database (disk read বাদ দিতে), web cache, spell checker, router-এ ব্যবহৃত।
 *
 * Double hashing কৌশল: hi(x) = h1 + i*h2 মাত্র দুটি থেকে k-টি hash দেয়।
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <assert.h>

typedef struct { uint8_t *bits; uint32_t m; int k; } Bloom;

static uint64_t mix64(uint64_t z) { z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); }

Bloom bloom_new(uint32_t m, int k) { Bloom b = {calloc((m + 7) / 8, 1), m, k}; return b; }
void bloom_add(Bloom *b, uint64_t x)
{
    uint64_t h = mix64(x);
    uint32_t h1 = (uint32_t)h, h2 = (uint32_t)(h >> 32) | 1;    /* বিজোড় step */
    for (int i = 0; i < b->k; i++) { uint32_t bit = (h1 + (uint32_t)i * h2) % b->m; b->bits[bit / 8] |= (uint8_t)(1u << (bit % 8)); }
}
int bloom_maybe(const Bloom *b, uint64_t x)
{
    uint64_t h = mix64(x);
    uint32_t h1 = (uint32_t)h, h2 = (uint32_t)(h >> 32) | 1;
    for (int i = 0; i < b->k; i++) { uint32_t bit = (h1 + (uint32_t)i * h2) % b->m; if (!(b->bits[bit / 8] >> (bit % 8) & 1)) return 0; }
    return 1;
}

int main(void)
{
    const int n = 10000;
    printf("n = %d keys\nbits/key   k   measured FP   theory FP   memory\n", n);
    int ks[] = {1, 3, 7}; int bpk[] = {4, 8, 10};
    for (int a = 0; a < 3; a++) {
        uint32_t m = (uint32_t)(n * bpk[a]);
        int k = ks[a];
        Bloom b = bloom_new(m, k);
        for (int i = 0; i < n; i++) bloom_add(&b, (uint64_t)i * 7919);              /* 7919-এর গুণিতক insert করো */
        for (int i = 0; i < n; i++) assert(bloom_maybe(&b, (uint64_t)i * 7919));   /* কখনো false negative নয় */
        int fp = 0, tests = 100000;
        for (int i = 0; i < tests; i++) fp += bloom_maybe(&b, 1000000007ULL + (uint64_t)i * 2);  /* কখনো insert করা হয়নি */
        double theory = pow(1 - exp(-(double)k * n / m), k);
        printf("%8d %3d   %10.4f%%  %9.4f%%   %6u bytes\n", bpk[a], k, 100.0 * fp / tests, 100 * theory, (m + 7) / 8);
        free(b.bits);
    }
    printf("(storing 10000 64-bit keys directly needs 80000 bytes, and more inside a hash table)\n");
    return 0;
}
