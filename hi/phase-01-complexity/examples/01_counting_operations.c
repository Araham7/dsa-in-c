/*
 * 01_counting_operations.c
 * ------------------------
 * विषय : एल्गोरिदम को सेकंड की जगह मूल ऑपरेशन गिनकर मापना।
 *
 * सेकंड मशीन, कंपाइलर और और क्या चल रहा है, उस पर निर्भर करते हैं।
 * मूल चरणों की संख्या सिर्फ़ एल्गोरिदम और इनपुट आकार n पर निर्भर करती है।
 * हम एक ग्लोबल काउंटर 'ops' जोड़ते हैं और हर मूल चरण पर इसे एक बढ़ाते हैं।
 */

#include <stdio.h>

static long long ops = 0;   /* ग्लोबल चरण काउंटर */

/* ऐरे का योग: हर एलिमेंट पर एक जोड़ -> n चरण -> O(n) */
long long sum_array(const int *a, int n)
{
    long long s = 0;
    for (int i = 0; i < n; i++) {
        s += a[i];
        ops++;              /* मूल ऑपरेशन गिनें */
    }
    return s;
}

/* जोड़े (i, j), i < j, गिनें जिनमें a[i] + a[j] == target।
   अंदर का लूप (n-1) + (n-2) + ... + 1 = n(n-1)/2 बार चलता है -> O(n^2) */
int count_pairs(const int *a, int n, int target)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            ops++;
            if (a[i] + a[j] == target) c++;
        }
    return c;
}

/* n कुछ भी हो, काम स्थिर -> O(1) */
int first_plus_last(const int *a, int n)
{
    ops++;
    return a[0] + a[n - 1];
}

int main(void)
{
    static int a[4000];
    for (int i = 0; i < 4000; i++) a[i] = i % 10;

    printf("%8s %14s %14s %14s\n", "n", "O(1) ops", "O(n) ops", "O(n^2) ops");
    for (int n = 500; n <= 4000; n *= 2) {
        long long o1, on, on2;
        ops = 0; first_plus_last(a, n); o1 = ops;
        ops = 0; sum_array(a, n);       on = ops;
        ops = 0; count_pairs(a, n, 9);  on2 = ops;
        printf("%8d %14lld %14lld %14lld\n", n, o1, on, on2);
    }
    printf("\nObserve: doubling n -> O(1) same, O(n) doubles, O(n^2) becomes 4x.\n");
    return 0;
}
