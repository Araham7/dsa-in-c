/*
 * 13_dynamic_memory.c
 * -------------------
 * विषय : malloc, calloc, realloc, free।
 *
 *   malloc(bytes)          -> बिना इनिशियलाइज़ मेमोरी (कचरा मान)
 *   calloc(count, size)    -> शून्य की गई मेमोरी
 *   realloc(ptr, newbytes) -> आकार बदलें; ब्लॉक नए एड्रेस पर खिसक सकता है
 *   free(ptr)              -> मेमोरी वापस; ptr dangling बन जाता है -> NULL करें
 *
 * सब विफलता पर NULL लौटाते हैं। हमेशा जाँचें।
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

    /* --- malloc: बाइट में आकार = count * sizeof(element) --- */
    int *a = malloc(n * sizeof *a);   /* 'sizeof *a' टाइप बदलने पर भी सही रहता है */
    if (a == NULL) { perror("malloc"); return 1; }
    for (int i = 0; i < n; i++) a[i] = i * i;   /* ख़ुद इनिशियलाइज़ करना होगा */
    print("malloc + filled:", a, n);

    /* --- calloc: शून्य से भरी --- */
    int *b = calloc(n, sizeof *b);
    if (b == NULL) { perror("calloc"); free(a); return 1; }
    print("calloc (zeros):", b, n);

    /* --- realloc: 'a' को 5 से 10 int तक बढ़ाएँ ---
       TEMP पॉइंटर इस्तेमाल करें। realloc विफल हो तो NULL लौटाता है पर पुराना ब्लॉक
       अब भी वैध है; सीधे a = realloc(a, ...) लिखने से वह लीक हो जाता। */
    int new_n = 10;
    int *tmp = realloc(a, new_n * sizeof *a);
    if (tmp == NULL) { perror("realloc"); free(a); free(b); return 1; }
    a = tmp;
    for (int i = n; i < new_n; i++) a[i] = -1;  /* नया हिस्सा बिना इनिशियलाइज़ है */
    print("after realloc to 10:", a, new_n);

    /* realloc छोटा भी कर सकता है */
    tmp = realloc(a, 3 * sizeof *a);
    if (tmp != NULL) a = tmp;
    print("after shrink to 3:", a, 3);

    /* --- free --- */
    free(a);
    a = NULL;       /* free के बाद ग़लती से उपयोग से बचाता है */
    free(b);
    b = NULL;
    free(NULL);     /* free(NULL) वैध है और कुछ नहीं करता */

    /* एक struct जैसा ऑब्जेक्ट आवंटित करें */
    double *pd = malloc(sizeof *pd);
    if (pd) {
        *pd = 2.5;
        printf("single double on heap = %.1f\n", *pd);
        free(pd);
    }
    return 0;
}
