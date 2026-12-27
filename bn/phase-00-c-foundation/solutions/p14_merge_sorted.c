/* সমস্যা 14: দুটি সাজানো অ্যারে নতুন malloc করা সাজানো অ্যারেতে মার্জ করো।
 *             a = [1 4 7], b = [2 3 8 9]  ->  [1 2 3 4 7 8 9]
 *
 * পদ্ধতি: তিনটি ইনডেক্স i (a), j (b), k (ফল)। a[i] আর b[j]-এর ছোটটা নাও;
 *           একটা অ্যারে শেষ হলে অন্যটির বাকিটা কপি করো।
 *           এটাই Merge Sort-এর (ফেজ 5) প্রাণকেন্দ্র।
 * সময় O(n + m), জায়গা O(n + m)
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
        if (a[i] <= b[j]) res[k++] = a[i++];   /* <= এটাকে স্থিতিশীল (stable) রাখে */
        else              res[k++] = b[j++];
    }
    while (i < n) res[k++] = a[i++];           /* a-র বাকিগুলো */
    while (j < m) res[k++] = b[j++];           /* b-র বাকিগুলো */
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
