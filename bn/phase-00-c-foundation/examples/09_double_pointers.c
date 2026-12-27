/*
 * 09_double_pointers.c
 * --------------------
 * বিষয় : পয়েন্টারের পয়েন্টার (int **)। তখন লাগে যখন কোনো ফাংশনকে বদলাতে হয়
 *         কলারের পয়েন্টার কোথায় নির্দেশ করবে (লিংকড লিস্টে খুব সাধারণ:
 *         head বদলানো)।
 *
 *     x           p            pp
 *   +----+     +------+     +------+
 *   | 5  | <-- | &x   | <-- | &p   |
 *   +----+     +------+     +------+
 *   **pp == *p == x == 5
 */

#include <stdio.h>
#include <stdlib.h>

/* ভুল: 'ptr' কলারের পয়েন্টারের কপি। malloc-এর ফল হারিয়ে যায়
   আর কলারের পয়েন্টার NULL-ই থাকে। (লিক এড়াতে আমরা এখানে free করি।) */
void allocate_wrong(int *ptr)
{
    ptr = malloc(sizeof(int));
    if (ptr) {
        *ptr = 99;
        free(ptr);
    }
}

/* ঠিক: আমরা কলারের পয়েন্টারের ঠিকানা পাই, তাই সেটা বদলাতে পারি। */
int allocate_right(int **ptr)
{
    *ptr = malloc(sizeof(int));    /* *ptr-ই কলারের পয়েন্টার */
    if (*ptr == NULL)
        return 0;                  /* ব্যর্থতা জানাও */
    **ptr = 99;                    /* যে int-কে এটা নির্দেশ করে */
    return 1;
}

/* দুটি পয়েন্টার অদলবদল করো (তারা যা নির্দেশ করে সেই মান নয়) */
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
    **pp = 50;                         /* দুই স্তর পেরিয়ে x বদলায় */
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

    /* main(int argc, char **argv)-এর argv-ও char** :
       স্ট্রিংয়ের পয়েন্টারের অ্যারে। */
    const char *words[] = {"tree", "graph", "heap"};
    const char **w = words;            /* প্রথম char*-এর পয়েন্টার */
    for (int i = 0; i < 3; i++)
        printf("words[%d] = %s\n", i, *(w + i));
    return 0;
}
