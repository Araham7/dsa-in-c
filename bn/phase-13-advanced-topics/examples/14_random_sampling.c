/* উদাহরণ 14: RANDOMISED অ্যালগরিদম যা তুমি সত্যিই ব্যবহার করবে।
 *   (a) FISHER-YATES shuffle: i = n-1 থেকে 1 পর্যন্ত, a[i]-কে a[0..i-এ RANDOM j]-এর সাথে swap করো।
 *       প্রতিটি permutation সমান সম্ভাব্য, O(n)।
 *       জনপ্রিয় BUG: 0..n-1-এ (পুরো অ্যারে) j দিয়ে swap - এটি biased!
 *       (n^n ফলাফল n! permutation-এ সমানভাবে ভাগ হয় না।)
 *   (b) RESERVOIR SAMPLING: অজানা দৈর্ঘ্যের STREAM থেকে k-টি item সমভাবে বাছো
 *       এক pass আর O(k) মেমরিতে: প্রথম k রাখো; item i (0-based, i >= k) probability
 *       k / (i + 1)-এ একটি random reservoir slot বদলায়।
 *   (c) pi-র Monte Carlo অনুমান (বর্গে random বিন্দু) - ত্রুটি 1/sqrt(N) হারে কমে।
 * বাস্তব জীবন: game-এ playlist বা deck shuffle; live stream থেকে log লাইন
 * sample করা; A/B test বরাদ্দ; randomised quicksort pivot।
 * chi-square-এর মতো spread দিয়ে frequency মেপে তুলনা করি।
 */
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

void shuffle(int *a, int n) { for (int i = n - 1; i > 0; i--) { int j = rnd(0, i), t = a[i]; a[i] = a[j]; a[j] = t; } }
void bad_shuffle(int *a, int n) { for (int i = 0; i < n; i++) { int j = rnd(0, n - 1), t = a[i]; a[i] = a[j]; a[j] = t; } }

static int perm_index(const int *a)                    /* 3টি উপাদান -> 0..5 */
{
    static const int p[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    for (int k = 0; k < 6; k++) if (a[0] == p[k][0] && a[1] == p[k][1] && a[2] == p[k][2]) return k;
    return -1;
}

void reservoir(int stream_len, int k, int *res)        /* stream item 0, 1, 2, ... */
{
    for (int i = 0; i < stream_len; i++) {
        if (i < k) res[i] = i;
        else { int j = rnd(0, i); if (j < k) res[j] = i; }   /* item i probability k/(i+1)-এ রাখো */
    }
}

int main(void)
{
    int good[6] = {0}, bad[6] = {0}, T = 600000;
    for (int t = 0; t < T; t++) {
        int a[3] = {0, 1, 2}, b[3] = {0, 1, 2};
        shuffle(a, 3); bad_shuffle(b, 3);
        good[perm_index(a)]++; bad[perm_index(b)]++;
    }
    printf("permutation counts out of %d (fair = %d each)\n  Fisher-Yates:", T, T / 6);
    for (int k = 0; k < 6; k++) printf(" %d", good[k]);
    printf("\n  naive swap:  ");
    for (int k = 0; k < 6; k++) printf(" %d", bad[k]);
    printf("\n");
    for (int k = 0; k < 6; k++) assert(fabs(good[k] - T / 6.0) < 0.02 * T / 6);   /* 2%-এর মধ্যে */
    int skewed = 0;
    for (int k = 0; k < 6; k++) skewed |= fabs(bad[k] - T / 6.0) > 0.05 * T / 6;
    assert(skewed);                                    /* naive সংস্করণ স্পষ্টতই অন্যায্য (4/27 বনাম 5/27) */

    int hits[100] = {0}, res[10], runs = 20000;
    for (int t = 0; t < runs; t++) { reservoir(100, 10, res); for (int i = 0; i < 10; i++) hits[res[i]]++; }
    for (int i = 0; i < 100; i++) assert(fabs(hits[i] - runs * 0.1) < 0.15 * runs * 0.1);   /* প্রতিটি item ~10% */
    printf("reservoir sampling: every one of 100 stream items picked about %d times (expected %d)\n", hits[50], runs / 10);

    long long inside = 0, N = 2000000;
    for (long long i = 0; i < N; i++) { double x = rnd(0, 1000000) / 1e6, y = rnd(0, 1000000) / 1e6; inside += x * x + y * y <= 1; }
    printf("Monte Carlo pi with %lld points: %.4f\n", N, 4.0 * inside / N);
    assert(fabs(4.0 * inside / N - 3.14159265358979323846) < 0.01);
    return 0;
}
