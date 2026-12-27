/* সমস্যা 02: একটি ফাংশন দুটি পূর্ণসংখ্যার যোগফল, বিয়োগফল, গুণফল আর ভাগফল
 *             আউটপুট প্যারামিটারের মাধ্যমে ফেরত দেয়।
 * পদ্ধতি : ফল পয়েন্টারের মাধ্যমে লেখো। শূন্য দিয়ে ভাগে 0 ফেরত দাও।
 */
#include <stdio.h>
#include <assert.h>

/* সফল হলে 1, b == 0 হলে 0 ফেরত দেয় (ভাগফল অসংজ্ঞায়িত) */
int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)
{
    *sum  = a + b;
    *diff = a - b;
    *prod = a * b;
    if (b == 0)
        return 0;                    /* কলার *quot ব্যবহার করবে না */
    *quot = (double)a / b;           /* কাস্ট করো যাতে আসল ভাগ পাওয়া যায় */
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
