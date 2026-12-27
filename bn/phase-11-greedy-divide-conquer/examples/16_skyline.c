/* উদাহরণ 16: Divide and conquer দিয়ে SKYLINE সমস্যা।
 *
 * Building (left, right, height)। Outline-কে "key point"
 * (x, height) হিসেবে output করো যেখানে height বদলায়।
 * D&C: left half আর right half-এর skyline, তারপর দুটি
 * outline দুটি sorted list-এর মতো MERGE করো: x ধরে বাঁ থেকে ডানে চলো,
 * প্রতিটি outline-এর বর্তমান height track করো, বদলালেই max(h1, h2) output করো।
 * T(n) = 2T(n/2) + O(n) = O(n log n)।  (Heap sweep-line-ও চলে।)
 * সব integer x অবস্থানে brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int x, h; } KP;
typedef struct { int l, r, h; } B;

static int merge_sky(const KP *a, int na, const KP *b, int nb, KP *out)
{
    int i = 0, j = 0, k = 0, h1 = 0, h2 = 0;
    while (i < na || j < nb) {
        int x;
        if (j >= nb || (i < na && a[i].x < b[j].x)) { x = a[i].x; h1 = a[i++].h; }
        else if (i >= na || b[j].x < a[i].x) { x = b[j].x; h2 = b[j++].h; }
        else { x = a[i].x; h1 = a[i++].h; h2 = b[j++].h; }          /* দুটোতে একই x */
        int h = h1 > h2 ? h1 : h2;
        if (k && out[k - 1].x == x) { out[k - 1].h = h; if (k > 1 && out[k - 2].h == h) k--; }
        else if (!k || out[k - 1].h != h) { out[k].x = x; out[k].h = h; k++; }
    }
    return k;
}

int skyline(const B *b, int lo, int hi, KP *out)       /* building b[lo..hi) */
{
    if (hi - lo == 0) return 0;
    if (hi - lo == 1) { out[0] = (KP){b[lo].l, b[lo].h}; out[1] = (KP){b[lo].r, 0}; return 2; }
    int mid = (lo + hi) / 2;
    KP *L = malloc(2 * (mid - lo) * sizeof(KP)), *R = malloc(2 * (hi - mid) * sizeof(KP));
    int nl = skyline(b, lo, mid, L), nr = skyline(b, mid, hi, R);
    int k = merge_sky(L, nl, R, nr, out);
    free(L); free(R);
    return k;
}

int main(void)
{
    B city[] = {{2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}};
    KP out[64];
    int k = skyline(city, 0, 5, out);
    KP want[] = {{2, 10}, {3, 15}, {7, 12}, {12, 0}, {15, 10}, {20, 8}, {24, 0}};
    assert(k == 7);
    for (int i = 0; i < k; i++) assert(out[i].x == want[i].x && out[i].h == want[i].h);
    B b[40];
    KP o[200];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 30);
        for (int i = 0; i < n; i++) { b[i].l = rnd(0, 40); b[i].r = b[i].l + rnd(1, 10); b[i].h = rnd(1, 9); }
        k = skyline(b, 0, n, o);
        int prev = 0, j = 0;                           /* brute: প্রতিটি unit [x, x+1)-এ height */
        for (int x = 0; x <= 52; x++) {
            int h = 0;
            for (int i = 0; i < n; i++) if (b[i].l <= x && x < b[i].r && b[i].h > h) h = b[i].h;
            if (h != prev) { assert(j < k && o[j].x == x && o[j].h == h); j++; prev = h; }
        }
        assert(j == k);
    }
    printf("skyline OK\n");
    return 0;
}
