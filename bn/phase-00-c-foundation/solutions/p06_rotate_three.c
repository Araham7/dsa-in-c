/* সমস্যা 06: তিনটি ভেরিয়েবল ঘোরাও: a পায় b-এর মান, b পায় c-এর, c পায় a-এর।
 *             (a,b,c) = (1,2,3) -> (2,3,1)
 */
#include <stdio.h>
#include <assert.h>

void rotate3(int *a, int *b, int *c)
{
    int first = *a;   /* শুধু একটি মান রাখতে হবে */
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
    rotate3(&a, &b, &c);           /* তিনবার ঘোরানো -> শুরুতে ফেরত */
    assert(a == 1 && b == 2 && c == 3);
    printf("p06 OK\n");
    return 0;
}
