/*
 * 08_kadane.c
 * -----------
 * विषय : Kadane का एल्गोरिदम - O(n) में लगातार subarray का अधिकतम योग।
 *
 * विचार: मान लें cur = index i पर ख़त्म होने वाले subarray का सबसे अच्छा योग।
 *   या तो पिछला सबसे अच्छा बढ़ाएँ (cur + a[i]) या a[i] से नया शुरू करें।
 *   cur = max(a[i], cur + a[i]);   best = max(best, cur)
 * अगर cur ऋणात्मक हो जाए तो वह आगे आने वाले को सिर्फ़ नुकसान कर सकता है, इसलिए हम दोबारा शुरू करते हैं।
 *
 *   a    = [-2  1 -3  4 -1  2  1 -5  4]
 *   cur  = [-2  1 -2  4  3  5  6  1  5]
 *   best = 6  (subarray 4 -1 2 1, indices 3..6)
 *
 * Circular संस्करण: सबसे अच्छा wrap-around subarray = total - (न्यूनतम subarray)।
 */

#include <stdio.h>
#include <assert.h>

long long kadane(const int *a, int n, int *start, int *end)
{
    long long best = a[0], cur = a[0];
    int s = 0;
    *start = *end = 0;
    for (int i = 1; i < n; i++) {
        if (cur + a[i] < a[i]) { cur = a[i]; s = i; }   /* i पर नया subarray शुरू करें */
        else cur += a[i];
        if (cur > best) { best = cur; *start = s; *end = i; }
    }
    return best;
}

long long max_circular(const int *a, int n)
{
    long long total = 0, best = a[0], cur_max = 0, worst = a[0], cur_min = 0;
    for (int i = 0; i < n; i++) {
        total += a[i];
        cur_max = (cur_max > 0 ? cur_max : 0) + a[i];  /* max के लिए Kadane */
        if (cur_max > best) best = cur_max;
        cur_min = (cur_min < 0 ? cur_min : 0) + a[i];  /* min के लिए Kadane */
        if (cur_min < worst) worst = cur_min;
    }
    if (best < 0) return best;          /* सभी ऋणात्मक: wrap करने का अर्थ होगा "ख़ाली" */
    return best > total - worst ? best : total - worst;
}

int main(void)
{
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int s, e;
    long long b = kadane(a, 9, &s, &e);
    printf("max subarray sum = %lld, indices %d..%d\n", b, s, e);
    assert(b == 6 && s == 3 && e == 6);

    int neg[] = {-5, -1, -8};
    assert(kadane(neg, 3, &s, &e) == -1 && s == 1);     /* best अकेला सबसे बड़ा है */

    int c[] = {5, -3, 5};
    printf("max circular sum of [5 -3 5] = %lld (5 + 5 wrapping)\n", max_circular(c, 3));
    assert(max_circular(c, 3) == 10);
    assert(max_circular(neg, 3) == -1);
    return 0;
}
