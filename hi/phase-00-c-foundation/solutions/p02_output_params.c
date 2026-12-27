/* प्रश्न 02: एक फ़ंक्शन दो पूर्णांकों का योग, अंतर, गुणनफल और भागफल
 *             आउटपुट पैरामीटर के ज़रिए लौटाता है।
 * तरीका : परिणाम पॉइंटर के ज़रिए लिखें। शून्य से भाग पर 0 लौटाएँ।
 */
#include <stdio.h>
#include <assert.h>

/* सफलता पर 1, b == 0 हो तो 0 लौटाता है (भागफल अपरिभाषित) */
int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)
{
    *sum  = a + b;
    *diff = a - b;
    *prod = a * b;
    if (b == 0)
        return 0;                    /* कॉलर को *quot इस्तेमाल नहीं करना चाहिए */
    *quot = (double)a / b;           /* कास्ट करें ताकि असली भाग मिले */
    return 1;
}

int main(void)
{
    int s, d, p;
    double q;
    int ok = calc(7, 2, &s, &d, &p, &q);
    assert(ok && s == 9 && d == 5 && p == 14 && q == 3.5);
    printf("7,2 -> sum=%d diff=%d prod=%d quot=%.2f\n", s, d, p, q);

    ok = calc(5, 0, &s, &d, &p, &q);
    assert(!ok && s == 5);
    printf("5,0 -> division by zero detected\n");
    printf("p02 OK\n");
    return 0;
}
