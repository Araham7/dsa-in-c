/*
 * 20_assert_debug.c
 * -----------------
 * विषय : बग जल्दी पकड़ने के लिए assert(), और एक DEBUG प्रिंट मैक्रो।
 *
 * assert(condition): शर्त ग़लत हो तो प्रोग्राम रुक जाता है और प्रिंट करता है
 * फ़ाइल + लाइन। -DNDEBUG के साथ कंपाइल करने पर बंद (रिलीज़ बिल्ड)।
 *
 * डिबग प्रिंट चालू करके कंपाइल:  gcc -Wall -DDEBUG 20_assert_debug.c
 */

#include <stdio.h>
#include <assert.h>

#ifdef DEBUG
  /* ##__VA_ARGS__ मैक्रो को कितने भी printf आर्ग्युमेंट लेने देता है */
  #define DBG(fmt, ...) fprintf(stderr, "[DEBUG %s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#else
  #define DBG(fmt, ...) ((void)0)     /* कुछ भी कंपाइल नहीं होता */
#endif

int get(const int *arr, int n, int i)
{
    assert(arr != NULL);              /* पूर्व-शर्त (precondition) जाँच */
    assert(i >= 0 && i < n);
    DBG("get index %d", i);
    return arr[i];
}

int factorial(int n)
{
    assert(n >= 0);
    int r = 1;
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}

int main(void)
{
    int a[] = {3, 1, 4, 1, 5};
    printf("a[2] = %d\n", get(a, 5, 2));

    /* छोटा सेल्फ़-टेस्ट: अपेक्षित परिणाम assert करें (हम अपना DSA कोड ऐसे ही जाँचते हैं) */
    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
    printf("all asserts passed\n");

    /* get(a, 5, 7);   <- टिप्पणी हटाएँ: प्रोग्राम "Assertion failed" के साथ रुक जाता है */
    return 0;
}
