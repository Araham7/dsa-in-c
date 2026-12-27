/* प्रश्न 05: Recursively
 *   (a) क्या ऐरे sorted है?
 *   (b) key की पहली घटना का index (या -1)
 *   (c) key की आख़िरी घटना का index (या -1): पहले बाकी में खोजें,
 *       और वहाँ न मिले तो वर्तमान तत्व जाँचें (call के बाद काम)।
 *   (d) key के सभी indices, एक आउटपुट ऐरे में लिखे
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

int sorted(const int *a, int n) { return n <= 1 || (a[0] <= a[1] && sorted(a + 1, n - 1)); }

int first_idx(const int *a, int n, int i, int key)
{
    if (i == n) return -1;
    if (a[i] == key) return i;
    return first_idx(a, n, i + 1, key);
}

int last_idx(const int *a, int n, int i, int key)
{
    if (i == n) return -1;
    int later = last_idx(a, n, i + 1, key);     /* पहले बाकी में देखें */
    if (later != -1) return later;
    return a[i] == key ? i : -1;
}

int all_idx(const int *a, int n, int i, int key, int *out)
{
    if (i == n) return 0;
    int k = 0;
    if (a[i] == key) out[k++] = i;
    return k + all_idx(a, n, i + 1, key, out + k);
}

int main(void)
{
    int a[] = {4, 7, 1, 7, 9, 7}, out[10];
    assert(first_idx(a, 6, 0, 7) == 1 && last_idx(a, 6, 0, 7) == 5 && first_idx(a, 6, 0, 5) == -1);
    assert(all_idx(a, 6, 0, 7, out) == 3 && out[2] == 5);
    int r[100];
    for (int t = 0; t < 500; t++) {
        int n = rnd_range(0, 100), key = rnd_range(0, 5), f = -1, l = -1, s = 1;
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 5);
        for (int i = 0; i < n; i++) if (r[i] == key) { if (f < 0) f = i; l = i; }
        for (int i = 1; i < n; i++) if (r[i - 1] > r[i]) s = 0;
        assert(first_idx(r, n, 0, key) == f && last_idx(r, n, 0, key) == l && sorted(r, n) == s);
    }
    printf("p05 OK\n");
    return 0;
}
