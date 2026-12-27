/* प्रश्न 14: दो क्रमबद्ध ऐरे को नए malloc किए क्रमबद्ध ऐरे में मिलाएँ।
 *             a = [1 4 7], b = [2 3 8 9]  ->  [1 2 3 4 7 8 9]
 *
 * तरीका: तीन इंडेक्स i (a), j (b), k (परिणाम)। a[i] और b[j] में से छोटा लें;
 *           जब एक ऐरे ख़त्म हो तो दूसरे का बाक़ी कॉपी करें।
 *           यह Merge Sort (फ़ेज़ 5) का दिल है।
 * समय O(n + m), जगह O(n + m)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *merge(const int *a, int n, const int *b, int m)
{
    int *res = malloc((n + m) * sizeof *res);
    if (res == NULL) return NULL;
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (a[i] <= b[j]) res[k++] = a[i++];   /* <= इसे स्थिर (stable) रखता है */
        else              res[k++] = b[j++];
    }
    while (i < n) res[k++] = a[i++];           /* a के बचे हुए */
    while (j < m) res[k++] = b[j++];           /* b के बचे हुए */
    return res;
}

int main(void)
{
    int a[] = {1, 4, 7}, b[] = {2, 3, 8, 9};
    int *r = merge(a, 3, b, 4);
    assert(r != NULL);
    int e[] = {1, 2, 3, 4, 7, 8, 9};
    for (int i = 0; i < 7; i++) {
        assert(r[i] == e[i]);
        printf("%d ", r[i]);
    }
    printf("\n");
    free(r);
    printf("p14 OK\n");
    return 0;
}
