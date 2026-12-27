/* সমস্যা 38: NUTS AND BOLTS। আলাদা আকারের n-টি nut আর n-টি bolt, প্রতিটি nut
 *             ঠিক একটি bolt-এ ফিট। শুধু NUT-কে BOLT-এর সাথে তুলনা করা যায় (কখনো nut
 *             nut-এর সাথে, bolt bolt-এর সাথে নয়)। সবগুলো মেলাও।
 * Quicksort-এর মতো D&C:
 *   1. একটি nut বাছো; BOLT-গুলো তার চারপাশে partition করো (ছোট / match / বড়)
 *   2. MATCHING BOLT দিয়ে NUT-গুলো একইভাবে partition করো
 *   3. এখন nut আর bolt মেলানো group-এ ভাগ: দুই দিকে recurse করো।
 * Random pivot-এ প্রত্যাশিত O(n log n)টি তুলনা।
 * "compare" function nut-bolt তুলনা গোনে, আর আমরা যাচাই করি প্রতিটি nut
 * তার bolt-এর সাথে জোড়ায় শেষ হয়।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "rnd.h"

static long long comparisons;
static int cmp_nb(int nut, int bolt) { comparisons++; return (nut > bolt) - (nut < bolt); }

/* arr[lo..hi]-কে অন্য set-এর 'pivot'-এর চারপাশে partition করো; match-এর index ফেরত দেয় */
static int partition(int *arr, int lo, int hi, int pivot, int arr_is_bolts)
{
    int i = lo;
    for (int j = lo; j < hi; j++) {
        int c = arr_is_bolts ? cmp_nb(pivot, arr[j]) : -cmp_nb(arr[j], pivot);   /* c > 0: arr[j] pivot-এর চেয়ে ছোট */
        if (c > 0) { int t = arr[i]; arr[i] = arr[j]; arr[j] = t; i++; }
        else if (c == 0) { int t = arr[j]; arr[j] = arr[hi]; arr[hi] = t; j--; }   /* match শেষে রাখো */
    }
    int t = arr[i]; arr[i] = arr[hi]; arr[hi] = t;     /* match দুই অংশের মাঝে যায় */
    return i;
}

void match(int *nuts, int *bolts, int lo, int hi)
{
    if (lo >= hi) return;
    int p = partition(bolts, lo, hi, nuts[lo + rnd(0, hi - lo)], 1);   /* random nut bolt ভাগ করে */
    int q = partition(nuts, lo, hi, bolts[p], 0);                      /* তার bolt nut ভাগ করে */
    assert(p == q);
    match(nuts, bolts, lo, p - 1);
    match(nuts, bolts, p + 1, hi);
}

int main(void)
{
    static int nuts[20000], bolts[20000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 20000);
        for (int i = 0; i < n; i++) nuts[i] = bolts[i] = i * 3 + 7;   /* আলাদা আকার */
        for (int i = n - 1; i > 0; i--) { int j = rnd(0, i), t = nuts[i]; nuts[i] = nuts[j]; nuts[j] = t; j = rnd(0, i); t = bolts[i]; bolts[i] = bolts[j]; bolts[j] = t; }
        comparisons = 0;
        match(nuts, bolts, 0, n - 1);
        for (int i = 0; i < n; i++) assert(nuts[i] == bolts[i]);
        if (it == 29) printf("n = %d: %lld nut-bolt comparisons (n log2 n is about %.0f)\n", n, comparisons, n * log2(n));
    }
    printf("p38 OK\n");
    return 0;
}
