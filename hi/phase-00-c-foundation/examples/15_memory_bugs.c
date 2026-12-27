/*
 * 15_memory_bugs.c
 * ----------------
 * विषय : C के सबसे आम मेमोरी बग, और उनसे कैसे बचें।
 *
 * यह फ़ाइल सुरक्षित रूप से चलती है। हर बग टिप्पणी में "BAD" संस्करण की तरह दिखाया गया है
 * जिसके बाद "GOOD" संस्करण है जो सचमुच चलता है।
 * किसी BAD लाइन से टिप्पणी हटाएँ और valgrind में चलाएँ:
 *     gcc -g 15_memory_bugs.c -o bugs && valgrind --leak-check=full ./bugs
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* BUG 1: लोकल वेरिएबल का एड्रेस लौटाना (फ़ंक्शन लौटते ही वह ख़त्म हो जाता है) */
/*
int *bad_make_number(void) {
    int x = 42;
    return &x;              // dangling पॉइंटर: x अब मौजूद नहीं
}
*/
int *good_make_number(void)
{
    int *x = malloc(sizeof *x);   /* हीप मेमोरी लौटने के बाद भी बची रहती है */
    if (x) *x = 42;
    return x;                     /* कॉलर को इसे मुक्त करना होगा */
}

int main(void)
{
    /* BUG 1 ठीक */
    int *num = good_make_number();
    if (num) { printf("1. number from heap = %d\n", *num); free(num); }

    /* BUG 2: मेमोरी लीक - ब्लॉक का इकलौता पॉइंटर खो देना
       BAD:  int *p = malloc(100); p = malloc(200);   // पहले 100 बाइट हमेशा के लिए गए */
    int *p = malloc(100);
    free(p);                      /* GOOD: पॉइंटर दोबारा इस्तेमाल करने से पहले free करें */
    p = malloc(200);
    free(p);
    printf("2. no leak: freed before re-assigning\n");

    /* BUG 3: USE AFTER FREE
       BAD:  free(q); printf("%d", *q);
       GOOD: free के बाद NULL करें और उपयोग से पहले जाँचें */
    int *q = malloc(sizeof *q);
    if (q) *q = 7;
    free(q);
    q = NULL;
    if (q != NULL) printf("%d\n", *q);
    printf("3. q set to NULL after free, so it is never used by mistake\n");

    /* BUG 4: DOUBLE FREE
       BAD:  free(r); free(r);   // क्रैश / हीप ख़राब
       GOOD: free(r); r = NULL; free(r);   // free(NULL) हानिरहित है */
    int *r = malloc(sizeof *r);
    free(r);
    r = NULL;
    free(r);
    printf("4. second free was on NULL -> harmless\n");

    /* BUG 5: बफ़र ओवरफ़्लो (अंत से आगे लिखना)
       BAD:  char s[5]; strcpy(s, "Hello");   // 6 बाइट चाहिए ('\0')!
       GOOD: लंबाई + 1 आवंटित करें */
    const char *word = "Hello";
    char *s = malloc(strlen(word) + 1);
    if (s) { strcpy(s, word); printf("5. copied safely: %s\n", s); free(s); }

    /* BUG 6: लूप में OFF-BY-ONE
       BAD:  for (i = 0; i <= n; i++) a[i] = 0;   // a[n] को छू लेता है
       GOOD: i < n */
    int a[5];
    for (int i = 0; i < 5; i++) a[i] = i;
    printf("6. last valid index is n-1 = %d\n", a[4]);

    /* BUG 7: बिना इनिशियलाइज़ मेमोरी (malloc कचरा देता है)
       GOOD: calloc इस्तेमाल करें या मान ख़ुद सेट करें */
    int *z = calloc(3, sizeof *z);
    if (z) { printf("7. calloc gave %d %d %d\n", z[0], z[1], z[2]); free(z); }

    /* BUG 8: NULL को dereference करना (जब malloc विफल हो या लिस्ट ख़ाली हो)
       GOOD: हमेशा जाँचें   if (ptr != NULL) ...  */
    printf("8. always check pointers against NULL before using them\n");
    return 0;
}
