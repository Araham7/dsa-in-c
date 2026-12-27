/* प्रश्न 06: तीन वेरिएबल घुमाएँ: a को b का मान, b को c का, c को a का।
 *             (a,b,c) = (1,2,3) -> (2,3,1)
 */
#include <stdio.h>
#include <assert.h>

void rotate3(int *a, int *b, int *c)
{
    int first = *a;   /* सिर्फ़ एक मान सहेजना है */
    *a = *b;
    *b = *c;
    *c = first;
}

int main(void)
{
    int a = 1, b = 2, c = 3;
    rotate3(&a, &b, &c);
    assert(a == 2 && b == 3 && c == 1);
    rotate3(&a, &b, &c);
    assert(a == 3 && b == 1 && c == 2);
    rotate3(&a, &b, &c);           /* तीन बार घुमाना -> शुरुआत पर वापस */
    assert(a == 1 && b == 2 && c == 3);
    printf("p06 OK\n");
    return 0;
}
