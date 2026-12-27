/*
 * 09_recursion_to_iteration.c
 * ---------------------------
 * Topic : Har recursion ko loop + EXPLICIT STACK se dobara likha ja sakta hai.
 *         Kaam ka jab recursion bahut gehra ho (stack overflow).
 *
 * (a) Tail recursion (call AAKHRI kaam hai) saadhaaran loop ban jaata hai:
 *       gcd(a, b) = gcd(b, a % b)   ->   while (b) { t = a % b; a = b; b = t; }
 * (b) Saamanya recursion: "abhi baaki kaam" ko apne stack par push karo.
 *     Udaharan: [lo, hi] ko aadhon mein todkar range ka jod.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

long long gcd_rec(long long a, long long b)  { return b ? gcd_rec(b, a % b) : a; }
long long gcd_loop(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

long long range_sum_rec(const int *a, int lo, int hi)
{
    if (lo == hi) return a[lo];
    int mid = (lo + hi) / 2;
    return range_sum_rec(a, lo, mid) + range_sum_rec(a, mid + 1, hi);
}

typedef struct { int lo, hi; } Frame;

long long range_sum_stack(const int *a, int n)
{
    Frame *st = malloc(n * sizeof *st);     /* zyada se zyada n baaki ranges */
    if (!st) return 0;
    int top = 0;
    long long total = 0;
    st[top++] = (Frame){0, n - 1};
    while (top > 0) {
        Frame f = st[--top];                /* pop */
        if (f.lo == f.hi) { total += a[f.lo]; continue; }
        int mid = (f.lo + f.hi) / 2;
        st[top++] = (Frame){f.lo, mid};     /* dono aadhe push karo */
        st[top++] = (Frame){mid + 1, f.hi};
    }
    free(st);
    return total;
}

int main(void)
{
    assert(gcd_rec(1071, 462) == 21 && gcd_loop(1071, 462) == 21);
    int a[1000];
    for (int i = 0; i < 1000; i++) a[i] = i * 7 % 13;
    long long r1 = range_sum_rec(a, 0, 999), r2 = range_sum_stack(a, 1000);
    printf("recursive sum = %lld, explicit-stack sum = %lld\n", r1, r2);
    assert(r1 == r2);
    return 0;
}
