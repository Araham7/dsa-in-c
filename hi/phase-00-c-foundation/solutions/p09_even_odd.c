/* प्रश्न 09: पॉइंटर से चलकर सम और विषम संख्याएँ गिनें
 *             (पॉइंटर शुरू से अंत तक, कोई इंडेक्स वेरिएबल नहीं)।
 * ध्यान दें: ऋणात्मक संख्याओं के लिए C में -3 % 2 == -1, इसलिए विषम के लिए "!= 0" जाँचें,
 *       "== 1" नहीं।
 */
#include <stdio.h>
#include <assert.h>

void count_even_odd(const int *begin, const int *end, int *evens, int *odds)
{
    *evens = *odds = 0;
    for (const int *p = begin; p != end; p++) {
        if (*p % 2 == 0) (*evens)++;   /* कोष्ठक ज़रूरी: (*evens)++ */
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
