/* Problem 08: EK pass mein sabse badi aur doosri sabse badi ALAG values dhoondho.
 *             Agar doosri sabse badi na ho (jaise sab barabar) to 0 return karo.
 * Approach : 'first' aur 'second' rakho. Har x ke liye:
 *              x > first          -> second = first, first = x
 *              first > x > second -> second = x
 * Time O(n), Space O(1)
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int two_largest(const int *a, int n, int *first, int *second)
{
    if (n < 2) return 0;
    int f = INT_MIN, s = INT_MIN;
    int has_second = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] > f) {
            if (i > 0) { s = f; has_second = 1; }  /* purana first second ban jaata hai */
            f = a[i];
        } else if (a[i] < f && (!has_second || a[i] > s)) {
            s = a[i];
            has_second = 1;
        }
    }
    *first = f;
    *second = s;
    return has_second;
}

int main(void)
{
    int f, s;
    int a[] = {12, 35, 1, 10, 34, 1};
    assert(two_largest(a, 6, &f, &s) && f == 35 && s == 34);

    int b[] = {10, 10, 10};
    assert(!two_largest(b, 3, &f, &s));          /* koi alag second nahi */

    int c[] = {-5, -2, -9};
    assert(two_largest(c, 3, &f, &s) && f == -2 && s == -5);

    int d[] = {5, 5, 3};                         /* max ke duplicates */
    assert(two_largest(d, 3, &f, &s) && f == 5 && s == 3);
    printf("p08 OK\n");
    return 0;
}
