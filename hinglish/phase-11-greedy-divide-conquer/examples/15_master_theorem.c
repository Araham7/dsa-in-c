/* Example 15: Kaam gin kar MASTER THEOREM ko dekhna.
 *
 * T(n) = a T(n/b) + n^d (aur T(1) = 1) ke liye, a ko b^d se compare karo:
 *   a <  b^d  -> T = Theta(n^d)            (top level haavi)
 *   a == b^d  -> T = Theta(n^d log n)      (har level same kaam karta hai)
 *   a >  b^d  -> T = Theta(n^(log_b a))    (leaves haavi)
 * Hum n = 2^10 .. 2^20 ke liye T(n) ko uske recurrence se exact nikaalte hain aur
 * predicted bound se bhaag dete hain: prediction sahi ho to ratio ek constant par tik jaata hai.
 *   merge sort      a=2 b=2 d=1  -> n log n
 *   binary search   a=1 b=2 d=0  -> log n
 *   Karatsuba       a=3 b=2 d=1  -> n^1.585
 *   Strassen        a=7 b=2 d=2  -> n^2.807
 *   "bad" D&C       a=2 b=2 d=2  -> n^2 (top-heavy)
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

static double T(int a, double n, int d) { return n <= 1 ? 1 : a * T(a, n / 2, d) + pow(n, d); }   /* b = 2 */

int main(void)
{
    struct { const char *name; int a, d; } r[] = {
        {"merge sort  2T(n/2)+n  ", 2, 1}, {"binary srch 1T(n/2)+1  ", 1, 0},
        {"Karatsuba   3T(n/2)+n  ", 3, 1}, {"Strassen    7T(n/2)+n^2", 7, 2}, {"top-heavy   2T(n/2)+n^2", 2, 2}};
    for (int i = 0; i < 5; i++) {
        int a = r[i].a, d = r[i].d;
        double crit = log2(a);                         /* b = 2 ke saath log_b a */
        printf("%s  ->  ", r[i].name);
        double last = 0;
        for (int p = 10; p <= 20; p += 5) {
            double n = pow(2, p), pred;
            if (fabs(crit - d) < 1e-9) pred = pow(n, d) * log2(n);
            else if (crit < d) pred = pow(n, d);
            else pred = pow(n, crit);
            last = T(a, n, d) / pred;
            printf("n=2^%d ratio %.3f   ", p, last);
        }
        printf("\n");
        assert(last > 0.3 && last < 8);                /* seemit: prediction sahi hai */
    }
    return 0;
}
