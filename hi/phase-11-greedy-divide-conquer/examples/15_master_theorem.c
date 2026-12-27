/* उदाहरण 15: काम गिनकर MASTER THEOREM को देखना।
 *
 * T(n) = a T(n/b) + n^d (और T(1) = 1) के लिए, a को b^d से compare करें:
 *   a <  b^d  -> T = Theta(n^d)            (top level हावी)
 *   a == b^d  -> T = Theta(n^d log n)      (हर level समान काम करता है)
 *   a >  b^d  -> T = Theta(n^(log_b a))    (leaves हावी)
 * हम n = 2^10 .. 2^20 के लिए T(n) को उसके recurrence से सटीक निकालते हैं और
 * predicted bound से भाग देते हैं: prediction सही हो तो ratio एक constant पर टिक जाता है।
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
        double crit = log2(a);                         /* b = 2 के साथ log_b a */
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
        assert(last > 0.3 && last < 8);                /* सीमित: prediction सही है */
    }
    return 0;
}
