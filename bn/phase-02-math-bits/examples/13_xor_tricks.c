/*
 * 13_xor_tricks.c
 * ---------------
 * বিষয় : XOR-এর ধর্ম আর তা দিয়ে সমাধান হওয়া বিখ্যাত সমস্যা।
 *
 *   x ^ 0 = x          x ^ x = 0
 *   বিনিময়যোগ্য ও সহযোজ্য: ক্রম গুরুত্বহীন
 *   => তালিকার XOR প্রতিটি জোড়সংখ্যক-বার আসা মান বাতিল করে।
 *
 * ব্যবহার:
 *   1. single number: প্রতিটি মান দুবার আসে একটি বাদে -> সব XOR করো
 *   2. 0..n-এ অনুপস্থিত সংখ্যা -> সব ইনডেক্স আর মান XOR করো
 *   3. temp ছাড়া অদলবদল (কৌতূহল, দ্রুত নয়)
 *   4. 1..n-এর XOR-এ পর্যায়-4 প্যাটার্ন: n, 1, n+1, 0
 */

#include <stdio.h>
#include <assert.h>

int single_number(const int *a, int n)
{
    int x = 0;
    for (int i = 0; i < n; i++) x ^= a[i];   /* জোড়াগুলো কাটাকাটি হয় */
    return x;
}

int missing_number(const int *a, int n)      /* a-তে 0..n থেকে n-টি ভিন্ন মান */
{
    int x = n;
    for (int i = 0; i < n; i++) x ^= i ^ a[i];
    return x;
}

unsigned xor_1_to_n(unsigned n)
{
    switch (n % 4) {
    case 0: return n;
    case 1: return 1;
    case 2: return n + 1;
    default: return 0;
    }
}

int main(void)
{
    int a[] = {4, 1, 2, 1, 2};
    printf("single number in {4,1,2,1,2} = %d\n", single_number(a, 5));

    int b[] = {3, 0, 1};                     /* 0..3 যেখানে 2 নেই */
    printf("missing number in {3,0,1} = %d\n", missing_number(b, 3));

    int x = 7, y = 9;
    x ^= y; y ^= x; x ^= y;
    printf("XOR swap: x=%d y=%d\n", x, y);

    unsigned acc = 0;
    for (unsigned n = 1; n <= 1000; n++) {
        acc ^= n;
        assert(acc == xor_1_to_n(n));
    }
    printf("xor(1..1000) = %u by formula\n", xor_1_to_n(1000));
    return 0;
}
