/* प्रश्न 01: पॉइंटर से दो पूर्णांक स्वैप करें।
 * तरीका : एड्रेस भेजें; एक मान रखने के लिए अस्थायी इस्तेमाल करें।
 * Time O(1), Space O(1)
 */
#include <stdio.h>
#include <assert.h>

void swap(int *a, int *b)
{
    int temp = *a;   /* a पर रखा मान सहेजें        */
    *a = *b;         /* b का मान a में कॉपी करें */
    *b = temp;       /* सहेजा गया मान b में डालें */
}

/* बोनस: XOR से बिना अस्थायी के स्वैप (सिर्फ़ तब चलता है जब a और b
 * अलग वेरिएबल हों - अगर दोनों एक ही int की ओर इशारा करें तो वह 0 हो जाता है!) */
void swap_xor(int *a, int *b)
{
    if (a == b) return;      /* aliasing से बचाव */
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

int main(void)
{
    int x = 3, y = 8;
    swap(&x, &y);
    assert(x == 8 && y == 3);
    printf("after swap: x=%d y=%d\n", x, y);

    swap_xor(&x, &y);
    assert(x == 3 && y == 8);
    printf("after swap_xor: x=%d y=%d\n", x, y);

    swap_xor(&x, &x);        /* एक ही वेरिएबल: बचाव हुआ, मान नहीं बदला */
    assert(x == 3);
    printf("p01 OK\n");
    return 0;
}
