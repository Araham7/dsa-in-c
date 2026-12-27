/* प्रश्न 37: हर सीमा के लिए, सबसे बड़ी जटिलता कौन-सी है जो
 *             लगभग 1 सेकंड (~1e8 सरल ऑपरेशन) में चले?
 * यह प्रोग्राम दिए गए n पर उम्मीदवार जटिलताएँ निकालता है और
 * वह चुनता है जो 1e8 बजट के अंदर रहे।
 */
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <assert.h>

typedef struct { const char *name; double (*cost)(double); } Cx;

static double c_fact(double n)  { return exp(lgamma(n + 1)); }
static double c_2n(double n)    { return pow(2, n) * n; }
static double c_n4(double n)    { return pow(n, 4); }
static double c_n3(double n)    { return n * n * n; }
static double c_n2(double n)    { return n * n; }
static double c_nlogn(double n) { return n * log2(n); }
static double c_n(double n)     { return n; }
static double c_sqrt(double n)  { return sqrt(n); }
static double c_log(double n)   { return log2(n); }

/* सबसे महँगी से सबसे सस्ती के क्रम में */
static const Cx order[] = {
    {"O(n!)", c_fact}, {"O(n 2^n)", c_2n}, {"O(n^4)", c_n4}, {"O(n^3)", c_n3},
    {"O(n^2)", c_n2}, {"O(n log n)", c_nlogn}, {"O(n)", c_n}, {"O(sqrt n)", c_sqrt},
    {"O(log n)", c_log},
};

const char *best_allowed(double n)
{
    int k = sizeof order / sizeof order[0];
    for (int i = 0; i < k; i++)
        if (order[i].cost(n) <= 1e8) return order[i].name;   /* सबसे महँगी जो फ़िट हो */
    return "too big";
}

int main(void)
{
    struct { double n; const char *expect; } t[] = {
        {10, "O(n!)"}, {20, "O(n 2^n)"}, {80, "O(n^4)"}, {400, "O(n^3)"}, {5000, "O(n^2)"},
        {1e6, "O(n log n)"}, {1e8, "O(n)"}, {1e15, "O(sqrt n)"}, {1e18, "O(log n)"},
    };
    for (int i = 0; i < 9; i++) {
        const char *b = best_allowed(t[i].n);
        printf("n = %-8g -> at most %s\n", t[i].n, b);
        assert(strcmp(b, t[i].expect) == 0);
    }
    printf("p37 OK\n");
    return 0;
}
