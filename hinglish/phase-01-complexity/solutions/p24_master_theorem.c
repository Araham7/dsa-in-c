/* Problem 24: T(n) = a T(n/b) + n^d log^k n ke liye ek chhota "Master Theorem calculator".
 *   crit = log_b(a)
 *   d < crit            -> Theta(n^crit)                  (case 1, leaves haavi)
 *   d == crit           -> Theta(n^d log^(k+1) n)         (case 2, santulit)
 *   d > crit            -> Theta(n^d log^k n)             (case 3, root haavi;
 *                          polynomial f ke liye regularity apne aap sahi hai)
 * Phir hum ise problem list par aur 4T(n/2)+n ke NUMERIC check par test karte hain.
 * k < 0 wala case 2 (jaise n / log n) is saral theorem ke bahar hai.
 */
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <assert.h>

/* jawab ko text ki tarah out mein likhta hai; case number return karta hai */
int master(double a, double b, double d, int k, char *out, size_t cap)
{
    double crit = log(a) / log(b);
    const double eps = 1e-9;
    if (d < crit - eps) {
        snprintf(out, cap, "Theta(n^%.3g)", crit);
        return 1;
    }
    if (fabs(d - crit) <= eps) {
        if (d == 0) snprintf(out, cap, "Theta(log^%d n)", k + 1);
        else        snprintf(out, cap, "Theta(n^%.3g log^%d n)", d, k + 1);
        return 2;
    }
    if (k == 0) snprintf(out, cap, "Theta(n^%.3g)", d);
    else        snprintf(out, cap, "Theta(n^%.3g log^%d n)", d, k);
    return 3;
}

/* numeric check: T(n) = 4T(n/2) + n n^2 ki tarah badhna chahiye */
static double T(long long n) { return n <= 1 ? 1 : 4 * T(n / 2) + n; }

int main(void)
{
    struct { const char *rec; double a, b, d; int k; int expect_case; const char *expect; } t[] = {
        {"T(n) = 2T(n/2) + n",       2, 2, 1,   0, 2, "Theta(n^1 log^1 n)"},
        {"T(n) = T(n/2) + 1",        1, 2, 0,   0, 2, "Theta(log^1 n)"},
        {"T(n) = 4T(n/2) + n",       4, 2, 1,   0, 1, "Theta(n^2)"},
        {"T(n) = 4T(n/2) + n^2",     4, 2, 2,   0, 2, "Theta(n^2 log^1 n)"},
        {"T(n) = 4T(n/2) + n^3",     4, 2, 3,   0, 3, "Theta(n^3)"},
        {"T(n) = 8T(n/2) + n^2",     8, 2, 2,   0, 1, "Theta(n^3)"},
        {"T(n) = 7T(n/2) + n^2",     7, 2, 2,   0, 1, "Theta(n^2.81)"},
        {"T(n) = 3T(n/2) + n",       3, 2, 1,   0, 1, "Theta(n^1.58)"},
        {"T(n) = 2T(n/2) + n log n", 2, 2, 1,   1, 2, "Theta(n^1 log^2 n)"},
        {"T(n) = 3T(n/4) + n log n", 3, 4, 1,   1, 3, "Theta(n^1 log^1 n)"},
        {"T(n) = 2T(n/4) + sqrt n",  2, 4, 0.5, 0, 2, "Theta(n^0.5 log^1 n)"},
        {"T(n) = 9T(n/3) + n",       9, 3, 1,   0, 1, "Theta(n^2)"},
        {"T(n) = T(2n/3) + 1",       1, 1.5, 0, 0, 2, "Theta(log^1 n)"},
    };
    int cnt = sizeof t / sizeof t[0];
    char buf[64];
    for (int i = 0; i < cnt; i++) {
        int c = master(t[i].a, t[i].b, t[i].d, t[i].k, buf, sizeof buf);
        printf("%-28s case %d  ->  %s\n", t[i].rec, c, buf);
        assert(c == t[i].expect_case);
        assert(strcmp(buf, t[i].expect) == 0);
    }

    /* numeric jaanch: T(n)/n^2 ek constant (yahan 2) ke paas jaana chahiye */
    for (long long n = 1 << 10; n <= (1 << 20); n <<= 5)
        printf("4T(n/2)+n : n=%8lld  T(n)/n^2 = %.4f\n", n, T(n) / ((double)n * n));
    printf("p24 OK\n");
    return 0;
}
