/*
 * 04_linear_vs_binary_search.c
 * ----------------------------
 * বিষয় : O(n) বনাম O(log n)। আমরা সবচেয়ে খারাপ ক্ষেত্রের তুলনা গুনি
 *         (এমন key খোঁজা যা নেই)।
 *
 * Binary search (শুধু সাজানো অ্যারে): মাঝখানে দেখো; সেই অর্ধেক ফেলে দাও
 * যেখানে key থাকতে পারে না। আকার n -> n/2 -> n/4 -> ... -> 1, তাই প্রায়
 * log2(n) + 1 ধাপ। ফেজ 5 এটা বিস্তারিত বোঝায়।
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static long long cmp_count;

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) {
        cmp_count++;
        if (a[i] == key) return i;
    }
    return -1;
}

int binary_search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;   /* (lo + hi) ওভারফ্লো এড়ায় */
        cmp_count++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; /* key ডান অর্ধেকে */
        else              hi = mid - 1; /* key বাঁ অর্ধেকে  */
    }
    return -1;
}

int main(void)
{
    int max_n = 1 << 20;                       /* প্রায় দশ লক্ষ */
    int *a = malloc(max_n * sizeof *a);
    if (!a) return 1;
    for (int i = 0; i < max_n; i++) a[i] = 2 * i;   /* সাজানো, জোড় সংখ্যা */

    printf("%10s %16s %16s %10s\n", "n", "linear cmps", "binary cmps", "log2(n)");
    for (int n = 16; n <= max_n; n *= 4) {
        long long lin, bin;
        cmp_count = 0; linear_search(a, n, -1); lin = cmp_count;   /* -1 অনুপস্থিত */
        cmp_count = 0; binary_search(a, n, -1); bin = cmp_count;
        printf("%10d %16lld %16lld %10.0f\n", n, lin, bin, log2(n));
    }
    free(a);
    return 0;
}
