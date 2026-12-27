/*
 * 03_arrays_strings_recursive.c
 * -----------------------------
 * Topic : Thinking of an array as "first element + the rest" (or a range lo..hi).
 *
 *   sum(a, n)      = a[0] + sum(a + 1, n - 1),   sum(a, 0) = 0
 *   max(a, n)      = bigger of a[0] and max(a + 1, n - 1)
 *   reverse(lo,hi) = swap a[lo], a[hi]; reverse(lo + 1, hi - 1)
 *   palindrome(s, lo, hi) = s[lo] == s[hi] && palindrome(s, lo + 1, hi - 1)
 *
 * Recipe: (1) what is the smallest input? (2) how do I shrink the input?
 *         (3) how do I combine the answer for the smaller input with my piece?
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

long long sum(const int *a, int n)
{
    if (n == 0) return 0;                   /* empty array */
    return a[0] + sum(a + 1, n - 1);        /* first + rest */
}

int max_of(const int *a, int n)             /* n >= 1 */
{
    if (n == 1) return a[0];
    int m = max_of(a + 1, n - 1);
    return a[0] > m ? a[0] : m;
}

void reverse(int *a, int lo, int hi)
{
    if (lo >= hi) return;                   /* 0 or 1 element left */
    int t = a[lo]; a[lo] = a[hi]; a[hi] = t;
    reverse(a, lo + 1, hi - 1);
}

int is_palindrome(const char *s, int lo, int hi)
{
    if (lo >= hi) return 1;
    if (s[lo] != s[hi]) return 0;           /* early exit */
    return is_palindrome(s, lo + 1, hi - 1);
}

int is_sorted(const int *a, int n)
{
    if (n <= 1) return 1;
    return a[0] <= a[1] && is_sorted(a + 1, n - 1);
}

int count_char(const char *s, char c)
{
    if (*s == '\0') return 0;
    return (*s == c) + count_char(s + 1, c);
}

int main(void)
{
    int a[] = {3, 9, 2, 7, 5};
    printf("sum = %lld, max = %d\n", sum(a, 5), max_of(a, 5));
    assert(sum(a, 5) == 26 && max_of(a, 5) == 9);

    reverse(a, 0, 4);
    printf("reversed: %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4]);
    assert(a[0] == 5 && a[4] == 3);

    const char *w = "malayalam";
    printf("%s palindrome? %d\n", w, is_palindrome(w, 0, (int)strlen(w) - 1));
    assert(is_palindrome(w, 0, 8) && !is_palindrome("ab", 0, 1));

    int s[] = {1, 2, 2, 5};
    assert(is_sorted(s, 4) && !is_sorted(a, 5));
    assert(count_char("mississippi", 's') == 4);
    return 0;
}
