/* সমস্যা 29: 0..n থেকে n-টি ভিন্ন সংখ্যা, একটি অনুপস্থিত। সেটি খোঁজো।
 *   (a) যোগফল সূত্র: n(n+1)/2 - sum   (ওভারফ্লো এড়াতে long long)
 *   (b) 0..n আর সব উপাদানের XOR  (ওভারফ্লো অসম্ভব)
 * বোনাস: 1..n যেখানে একটি সংখ্যা অনুপস্থিত আর একটি দ্বিগুণ -> যোগফল আর
 *        বর্গের যোগফল দুটোই ব্যবহার করো (দুটি সমীকরণ, দুটি অজানা)।
 */
#include <stdio.h>
#include <assert.h>

int missing_sum(const int *a, int n) { long long s = (long long)n * (n + 1) / 2; for (int i = 0; i < n; i++) s -= a[i]; return (int)s; }
int missing_xor(const int *a, int n) { int x = n; for (int i = 0; i < n; i++) x ^= i ^ a[i]; return x; }

/* a-তে 1..n আছে যেখানে একটি মান 'dup' দুবার আর 'miss' অনুপস্থিত */
void dup_and_missing(const int *a, int n, int *dup, int *miss)
{
    long long s = 0, sq = 0;
    for (int i = 0; i < n; i++) {
        s  += a[i] - (i + 1);                         /* dup - miss            */
        sq += (long long)a[i] * a[i] - (long long)(i + 1) * (i + 1);   /* dup^2 - miss^2 */
    }
    long long sum_dm = sq / s;                        /* dup + miss            */
    *dup  = (int)((s + sum_dm) / 2);
    *miss = (int)(sum_dm - *dup);
}

int main(void)
{
    int a[] = {3, 0, 1};
    int b[] = {9, 6, 4, 2, 3, 5, 7, 0, 1};
    assert(missing_sum(a, 3) == 2 && missing_xor(a, 3) == 2);
    assert(missing_sum(b, 9) == 8 && missing_xor(b, 9) == 8);

    int c[] = {1, 2, 2, 4};
    int d, m;
    dup_and_missing(c, 4, &d, &m);
    assert(d == 2 && m == 3);
    printf("p29 OK\n");
    return 0;
}
