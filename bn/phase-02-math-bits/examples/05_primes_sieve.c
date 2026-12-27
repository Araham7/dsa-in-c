/*
 * 05_primes_sieve.c
 * -----------------
 * বিষয় : মৌলিকতা পরীক্ষা আর Sieve of Eratosthenes।
 *
 * Trial division: ভাজক 2..sqrt(n) পরীক্ষা                 প্রতি সংখ্যা O(sqrt n)
 * Sieve: N পর্যন্ত সব মৌলিক একসাথে খোঁজো                  O(N log log N)
 *
 *   শুরু: 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
 *   p=2 : কাটো 4 6 8 10 12 14 16 18 20
 *   p=3 : কাটো 9 15           (6, 12, 18 আগেই কাটা; p*p = 9 থেকে শুরু)
 *   p=5 : 25 > 20 -> থামো। না-কাটা সংখ্যাগুলো মৌলিক।
 *   মৌলিক: 2 3 5 7 11 13 17 19
 *
 * p*p থেকে কেন শুরু? প্রতিটি ছোট গুণিতক k*p (k < p)-এর একটি ছোট মৌলিক
 * উৎপাদক আছে আর সেটা আগেই কাটা পড়েছে।
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int is_prime(long long n)
{
    if (n < 2) return 0;
    if (n < 4) return 1;                     /* 2 আর 3 */
    if (n % 2 == 0 || n % 3 == 0) return 0;
    /* 3-এর বড় প্রতিটি মৌলিক 6k - 1 বা 6k + 1 রূপের -> শুধু সেগুলো পরীক্ষা করো */
    for (long long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

/* একটি অ্যারে ফেরত দেয় যেখানে is_p[i] == 1 কেবল i মৌলিক হলে (কলার মুক্ত করে) */
char *sieve(int N)
{
    char *is_p = malloc(N + 1);
    if (!is_p) return NULL;
    for (int i = 0; i <= N; i++) is_p[i] = 1;
    is_p[0] = 0;
    if (N >= 1) is_p[1] = 0;
    for (long long p = 2; p * p <= N; p++) {
        if (!is_p[p]) continue;              /* p যৌগিক: তার গুণিতক আগেই হয়ে গেছে */
        for (long long m = p * p; m <= N; m += p)
            is_p[m] = 0;
    }
    return is_p;
}

int main(void)
{
    int N = 100;
    char *is_p = sieve(N);
    if (!is_p) return 1;
    printf("Primes <= %d:\n", N);
    int count = 0;
    for (int i = 2; i <= N; i++)
        if (is_p[i]) { printf("%d ", i); count++; }
    printf("\n(%d primes)\n", count);

    for (int i = 0; i <= N; i++) assert(is_p[i] == is_prime(i));   /* দুটোই মেলে */
    free(is_p);

    int big = 10000000;
    char *s = sieve(big);
    if (!s) return 1;
    int c = 0;
    for (int i = 2; i <= big; i++) c += s[i];
    printf("primes <= 10^7: %d\n", c);
    assert(c == 664579);
    free(s);

    printf("is_prime(1000000007) = %d (a popular modulus)\n", is_prime(1000000007));
    return 0;
}
