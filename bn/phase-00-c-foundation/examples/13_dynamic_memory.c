/*
 * 13_dynamic_memory.c
 * -------------------
 * বিষয় : malloc, calloc, realloc, free।
 *
 *   malloc(bytes)          -> ইনিশিয়ালাইজ না করা মেমরি (আবর্জনা মান)
 *   calloc(count, size)    -> শূন্য করা মেমরি
 *   realloc(ptr, newbytes) -> আকার বদলাও; ব্লক নতুন ঠিকানায় সরতে পারে
 *   free(ptr)              -> মেমরি ফেরত; ptr dangling হয়ে যায় -> NULL করো
 *
 * সবাই ব্যর্থ হলে NULL ফেরত দেয়। সবসময় যাচাই করো।
 */

#include <stdio.h>
#include <stdlib.h>

void print(const char *label, const int *a, int n)
{
    printf("%-22s", label);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int n = 5;

    /* --- malloc: বাইটে আকার = count * sizeof(element) --- */
    int *a = malloc(n * sizeof *a);   /* 'sizeof *a' টাইপ বদলালেও ঠিক থাকে */
    if (a == NULL) { perror("malloc"); return 1; }
    for (int i = 0; i < n; i++) a[i] = i * i;   /* নিজেকেই ইনিশিয়ালাইজ করতে হবে */
    print("malloc + filled:", a, n);

    /* --- calloc: শূন্যে ভরা --- */
    int *b = calloc(n, sizeof *b);
    if (b == NULL) { perror("calloc"); free(a); return 1; }
    print("calloc (zeros):", b, n);

    /* --- realloc: 'a'-কে 5 থেকে 10টি int-এ বাড়াও ---
       TEMP পয়েন্টার ব্যবহার করো। realloc ব্যর্থ হলে NULL দেয় কিন্তু পুরোনো ব্লক
       এখনো বৈধ; সরাসরি a = realloc(a, ...) লিখলে সেটা লিক হতো। */
    int new_n = 10;
    int *tmp = realloc(a, new_n * sizeof *a);
    if (tmp == NULL) { perror("realloc"); free(a); free(b); return 1; }
    a = tmp;
    for (int i = n; i < new_n; i++) a[i] = -1;  /* নতুন অংশ ইনিশিয়ালাইজ করা নয় */
    print("after realloc to 10:", a, new_n);

    /* realloc ছোটও করতে পারে */
    tmp = realloc(a, 3 * sizeof *a);
    if (tmp != NULL) a = tmp;
    print("after shrink to 3:", a, 3);

    /* --- free --- */
    free(a);
    a = NULL;       /* free-এর পর ভুল ব্যবহার আটকায় */
    free(b);
    b = NULL;
    free(NULL);     /* free(NULL) বৈধ, কিছুই করে না */

    /* একটি struct-এর মতো অবজেক্ট বরাদ্দ করো */
    double *pd = malloc(sizeof *pd);
    if (pd) {
        *pd = 2.5;
        printf("single double on heap = %.1f\n", *pd);
        free(pd);
    }
    return 0;
}
