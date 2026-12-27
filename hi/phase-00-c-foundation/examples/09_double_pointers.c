/*
 * 09_double_pointers.c
 * --------------------
 * विषय : पॉइंटर का पॉइंटर (int **)। तब चाहिए जब किसी फ़ंक्शन को बदलना हो
 *         कि कॉलर का पॉइंटर कहाँ इशारा करे (लिंक्ड लिस्ट में बहुत आम:
 *         head बदलना)।
 *
 *     x           p            pp
 *   +----+     +------+     +------+
 *   | 5  | <-- | &x   | <-- | &p   |
 *   +----+     +------+     +------+
 *   **pp == *p == x == 5
 */

#include <stdio.h>
#include <stdlib.h>

/* ग़लत: 'ptr' कॉलर के पॉइंटर की कॉपी है। malloc का परिणाम खो जाता है
   और कॉलर का पॉइंटर NULL ही रहता है। (लीक से बचने के लिए हम यहाँ free करते हैं।) */
void allocate_wrong(int *ptr)
{
    ptr = malloc(sizeof(int));
    if (ptr) {
        *ptr = 99;
        free(ptr);
    }
}

/* सही: हमें कॉलर के पॉइंटर का एड्रेस मिलता है, इसलिए हम उसे बदल सकते हैं। */
int allocate_right(int **ptr)
{
    *ptr = malloc(sizeof(int));    /* *ptr ही कॉलर का पॉइंटर है */
    if (*ptr == NULL)
        return 0;                  /* विफलता बताएँ */
    **ptr = 99;                    /* वह int जिसकी ओर यह इशारा करता है */
    return 1;
}

/* दो पॉइंटर स्वैप करें (उनके मान नहीं जिनकी ओर वे इशारा करते हैं) */
void swap_pointers(int **a, int **b)
{
    int *t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    int x = 5;
    int *p = &x;
    int **pp = &p;

    printf("x=%d  *p=%d  **pp=%d\n", x, *p, **pp);
    **pp = 50;                         /* दो स्तर से x बदलता है */
    printf("after **pp = 50, x = %d\n", x);

    int *a = NULL;
    allocate_wrong(a);
    printf("after allocate_wrong, a is %s\n", a == NULL ? "still NULL" : "set");

    if (allocate_right(&a))
        printf("after allocate_right, *a = %d\n", *a);
    free(a);

    int m = 1, n = 2;
    int *pm = &m, *pn = &n;
    swap_pointers(&pm, &pn);
    printf("after swap_pointers: *pm=%d *pn=%d (m=%d n=%d unchanged)\n", *pm, *pn, m, n);

    /* main(int argc, char **argv) का argv भी char** है :
       स्ट्रिंगों के पॉइंटरों का ऐरे। */
    const char *words[] = {"tree", "graph", "heap"};
    const char **w = words;            /* पहले char* का पॉइंटर */
    for (int i = 0; i < 3; i++)
        printf("words[%d] = %s\n", i, *(w + i));
    return 0;
}
