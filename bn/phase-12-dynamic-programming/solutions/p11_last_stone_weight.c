/* সমস্যা 11: Last stone weight II। দুটি পাথর x <= y ভাঙো: সমান হলে দুটোই অদৃশ্য,
 *             নইলে একটি পাথর y - x থাকে। শেষ পাথরের ক্ষুদ্রতম সম্ভাব্য ওজন
 *             কত (না থাকলে 0)?
 * লুকানো গঠন: শেষ ওজন পাথরের দুটি group-এ (চিহ্ন + আর -) কোনো ভাগের জন্য
 * |sum(A) - sum(B)|, আর প্রতিটি ভাগ অর্জনযোগ্য। তাই এটি
 * "closest partition" সমস্যা: total/2-এর সমান বা ছোট বৃহত্তম subset sum।
 * প্রতিটি smashing ক্রম simulate করা brute force দিয়ে যাচাই (ছোট n)।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int last_stone(const int *a, int n)
{
    int S = 0;
    char can[3001] = {0};
    for (int i = 0; i < n; i++) S += a[i];
    can[0] = 1;
    for (int i = 0; i < n; i++) for (int s = S / 2; s >= a[i]; s--) if (can[s - a[i]]) can[s] = 1;
    for (int s = S / 2; s >= 0; s--) if (can[s]) return S - 2 * s;
    return S;
}

static int best;
static void smash(int *a, int n)                       /* প্রতিটি ধাপে প্রতিটি জোড়া চেষ্টা করো */
{
    if (n <= 1) { int w = n ? a[0] : 0; if (w < best) best = w; return; }
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        int b[8], m = 0;
        for (int k = 0; k < n; k++) if (k != i && k != j) b[m++] = a[k];
        int d = a[i] > a[j] ? a[i] - a[j] : a[j] - a[i];
        if (d) b[m++] = d;
        smash(b, m);
    }
}

int main(void)
{
    int a[] = {2, 7, 4, 1, 8, 1};
    assert(last_stone(a, 6) == 1);
    int x[8], y[8];
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 6);
        for (int i = 0; i < n; i++) x[i] = y[i] = rnd(1, 20);
        best = 1 << 30;
        smash(y, n);
        assert(last_stone(x, n) == best);
    }
    printf("p11 OK\n");
    return 0;
}
