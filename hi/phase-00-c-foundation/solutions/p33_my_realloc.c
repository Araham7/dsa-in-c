/* प्रश्न 33: सिर्फ़ malloc, memcpy और free से my_realloc(ptr, old_size, new_size)
 *             लिखें। असली realloc जैसा व्यवहार:
 *               - ptr == NULL      -> malloc(new_size) जैसा
 *               - new_size == 0    -> ptr मुक्त करता है, NULL लौटाता है
 *               - min(old, new) बाइट कॉपी करें
 *               - विफलता पर NULL लौटाएँ और ptr को न छुएँ
 * (असली realloc पुराना आकार अंदर से जानता है; हमें बताना पड़ता है।)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void *my_realloc(void *ptr, size_t old_size, size_t new_size)
{
    if (ptr == NULL) return malloc(new_size);
    if (new_size == 0) { free(ptr); return NULL; }
    void *fresh = malloc(new_size);
    if (fresh == NULL) return NULL;                   /* पुराना ब्लॉक अब भी वैध */
    memcpy(fresh, ptr, old_size < new_size ? old_size : new_size);
    free(ptr);
    return fresh;
}

int main(void)
{
    int *a = my_realloc(NULL, 0, 3 * sizeof(int));   /* malloc जैसा */
    assert(a);
    a[0] = 1; a[1] = 2; a[2] = 3;

    int *b = my_realloc(a, 3 * sizeof(int), 6 * sizeof(int));  /* बढ़ाएँ */
    assert(b && b[0] == 1 && b[2] == 3);
    b[5] = 99;

    int *c = my_realloc(b, 6 * sizeof(int), 2 * sizeof(int));  /* घटाएँ */
    assert(c && c[1] == 2);

    assert(my_realloc(c, 2 * sizeof(int), 0) == NULL);         /* मुक्त करता है */
    printf("p33 OK\n");
    return 0;
}
