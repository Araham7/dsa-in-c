/* সমস্যা 24: T(n) = a T(n/b) + n^d log^k n-এর জন্য একটি ছোট "মাস্টার থিওরেম ক্যালকুলেটর"।
 *   crit = log_b(a)
 *   d < crit            -> Theta(n^crit)                  (ক্ষেত্র 1, পাতা প্রধান)
 *   d == crit           -> Theta(n^d log^(k+1) n)         (ক্ষেত্র 2, ভারসাম্য)
 *   d > crit            -> Theta(n^d log^k n)             (ক্ষেত্র 3, root প্রধান;
 *                          বহুপদী f-এ নিয়মিততা আপনা থেকেই খাটে)
 * তারপর আমরা এটা সমস্যা তালিকায় আর 4T(n/2)+n-এর সংখ্যাগত যাচাইয়ে পরীক্ষা করি।
 * k < 0 সহ ক্ষেত্র 2 (যেমন n / log n) এই সরল থিওরেমের বাইরে।
 */
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <assert.h>

/* উত্তর টেক্সট হিসেবে out-এ লেখে; ক্ষেত্র নম্বর ফেরত দেয় */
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

/* সংখ্যাগত যাচাই: T(n) = 4T(n/2) + n যেন n^2-এর মতো বাড়ে */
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

    /* সংখ্যাগত যাচাই: T(n)/n^2 যেন একটা ধ্রুবকের (এখানে 2) কাছে যায় */
    for (long long n = 1 << 10; n <= (1 << 20); n <<= 5)
        printf("4T(n/2)+n : n=%8lld  T(n)/n^2 = %.4f\n", n, T(n) / ((double)n * n));
    printf("p24 OK\n");
    return 0;
}
