/* সমস্যা 37: প্রতিটি সীমার জন্য, সবচেয়ে বড় কোন জটিলতা
 *             প্রায় 1 সেকেন্ডে (~1e8 সরল অপারেশন) চলে?
 * এই প্রোগ্রাম প্রদত্ত n-এ প্রার্থী জটিলতাগুলো হিসাব করে আর
 * সেটা বাছে যা 1e8 বাজেটের মধ্যে থাকে।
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

/* সবচেয়ে ব্যয়বহুল থেকে সস্তা ক্রমে */
static const Cx order[] = {
    {"O(n!)", c_fact}, {"O(n 2^n)", c_2n}, {"O(n^4)", c_n4}, {"O(n^3)", c_n3},
    {"O(n^2)", c_n2}, {"O(n log n)", c_nlogn}, {"O(n)", c_n}, {"O(sqrt n)", c_sqrt},
    {"O(log n)", c_log},
};

const char *best_allowed(double n)
{
    int k = sizeof order / sizeof order[0];
    for (int i = 0; i < k; i++)
        if (order[i].cost(n) <= 1e8) return order[i].name;   /* সবচেয়ে ব্যয়বহুল যা খাপ খায় */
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
