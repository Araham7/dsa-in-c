/*
 * 10_amortized_vector.c
 * ---------------------
 * বিষয় : ডায়নামিক অ্যারের AMORTISED বিশ্লেষণ (ফেজ 0, উদাহরণ 14)।
 *
 * অ্যারে ভরে গেলে আমরা বড় ব্লক বরাদ্দ করে প্রতিটি এলিমেন্ট কপি করি।
 * আমরা তিনটি বৃদ্ধি নীতিতে n push-এর মোট এলিমেন্ট কপি গুনি:
 *   +1 করে বাড়াও    : কপি = 1 + 2 + ... + (n-1) ~ n^2/2    -> প্রতি push O(n)
 *   +100 করে বাড়াও  : তবুও ~ n^2 / 200                     -> প্রতি push O(n)
 *   x2 করে বাড়াও    : কপি = 1 + 2 + 4 + ... < 2n           -> প্রতি push O(1) (amortised)
 *   x1.5 করে বাড়াও  : কপি < 3n                              -> এটাও O(1) amortised
 * এখানে আসল মেমরি বরাদ্দ হয় না: আমরা শুধু গণনা অনুকরণ করি।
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
            copies += size;            /* প্রতিটি এলিমেন্ট নতুন ব্লকে সরানো */
            cap = grow(cap);
        }
        size++;                        /* push নিজেই */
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
