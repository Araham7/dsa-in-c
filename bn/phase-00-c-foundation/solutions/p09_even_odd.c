/* সমস্যা 09: পয়েন্টার হাঁটিয়ে জোড় ও বিজোড় সংখ্যা গোনো
 *             (পয়েন্টার শুরু থেকে শেষ পর্যন্ত, কোনো ইনডেক্স ভেরিয়েবল নেই)।
 * লক্ষ করো: ঋণাত্মক সংখ্যায় C-তে -3 % 2 == -1, তাই বিজোড়ের জন্য "!= 0" পরীক্ষা করো,
 *       "== 1" নয়।
 */
#include <stdio.h>
#include <assert.h>

void count_even_odd(const int *begin, const int *end, int *evens, int *odds)
{
    *evens = *odds = 0;
    for (const int *p = begin; p != end; p++) {
        if (*p % 2 == 0) (*evens)++;   /* বন্ধনী লাগবে: (*evens)++ */
        else             (*odds)++;
    }
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5, -3, -4, 0};
    int e, o;
    count_even_odd(a, a + 8, &e, &o);
    printf("evens=%d odds=%d\n", e, o);
    assert(e == 4 && o == 4);
    printf("p09 OK\n");
    return 0;
}
