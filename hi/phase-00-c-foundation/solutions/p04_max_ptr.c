/* प्रश्न 04: (a) void add_n(int *x, int n) कॉलर के वेरिएबल में n जोड़ता है।
 *             (b) int *max_ptr(int *a, int *b) बड़े वाले का पॉइंटर लौटाता है।
 *                 फिर लौटे पॉइंटर से बड़े मान को 0 करें।
 */
#include <stdio.h>
#include <assert.h>

void add_n(int *x, int n)
{
    *x += n;                 /* कॉलर का int बदलें */
}

int *max_ptr(int *a, int *b)
{
    return (*a >= *b) ? a : b;   /* एड्रेस लौटाएँ, मान नहीं */
}

int main(void)
{
    int v = 10;
    add_n(&v, 5);
    assert(v == 15);

    int p = 4, q = 9;
    int *big = max_ptr(&p, &q);  /* big q की ओर इशारा करता है */
    assert(big == &q);
    *big = 0;                    /* स्वयं q को बदलता है */
    assert(q == 0 && p == 4);
    printf("v=%d p=%d q=%d\np04 OK\n", v, p, q);
    return 0;
}
