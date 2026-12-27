/* प्रश्न 20: एक "k-sorted" ऐरे: हर तत्व अपने sorted स्थान से अधिकतम k
 *             स्थान दूर है। इसे sort करें।
 * Insertion sort हर तत्व को अधिकतम k कदम हिलाता है -> O(n k), जो
 * k छोटा हो तो O(n log n) को हराता है। (आकार k+1 का heap O(n log k) देता है - Phase 9।)
 * हम windows के अंदर shuffle करके k-sorted ऐरे बनाते हैं और shift गिनती जाँचते हैं।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

long long insertion(int *a, int n)
{
    long long moves = 0;
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; moves++; }
        a[j + 1] = key;
    }
    return moves;
}

int main(void)
{
    enum { N = 5000 };
    static int a[N], b[N];
    for (int k = 1; k <= 20; k += 4) {
        for (int i = 0; i < N; i++) a[i] = i;
        for (int start = 0; start < N; start += k + 1)          /* k+1 के ब्लॉकों के अंदर shuffle */
            for (int i = start; i < start + k && i + 1 < N; i++) {
                int j = i + sc_rand(0, (start + k < N - 1 ? start + k : N - 1) - i);
                int t = a[i]; a[i] = a[j]; a[j] = t;
            }
        for (int i = 0; i < N; i++) { assert(a[i] - i <= k && i - a[i] <= k); b[i] = a[i]; }
        long long mv = insertion(b, N);
        assert(sc_same_as_qsort(a, b, N));
        assert(mv <= (long long)N * k);
        printf("k=%2d: %lld shifts (bound n*k = %d)\n", k, mv, N * k);
    }
    printf("p20 OK\n");
    return 0;
}
