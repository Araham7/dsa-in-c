/* प्रश्न 22: अगला lexicographic क्रमचय, in place। अगर ऐरे सबसे
 *             बड़ा क्रमचय है, तो सबसे छोटे पर wrap करें (बढ़ते क्रम में sorted)।
 *   [1,2,3] -> [1,3,2],  [3,2,1] -> [1,2,3],  [1,1,5] -> [1,5,1]
 * एल्गोरिदम:
 *   1. a[i] < a[i+1] वाला सबसे बड़ा i खोजें   ("pivot"); न हो तो सब उलटें
 *   2. a[j] > a[i] वाला सबसे बड़ा j > i खोजें; a[i], a[j] स्वैप करें
 *   3. a[i+1 .. end] उलटें  (वह घट रहा था, अब बढ़ता हुआ हो जाता है)
 *   [1,3,5,4,2]: pivot 3 (i=1), 4 से स्वैप -> [1,4,5,3,2], पूँछ उलटें -> [1,4,2,3,5]
 */
#include <stdio.h>
#include <assert.h>

static void reverse(int *a, int l, int r) { while (l < r) { int t = a[l]; a[l++] = a[r]; a[r--] = t; } }

int next_permutation(int *a, int n)        /* अगर wrap हुआ तो 0 लौटाता है */
{
    int i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;
    if (i < 0) { reverse(a, 0, n - 1); return 0; }
    int j = n - 1;
    while (a[j] <= a[i]) j--;
    int t = a[i]; a[i] = a[j]; a[j] = t;
    reverse(a, i + 1, n - 1);
    return 1;
}

int main(void)
{
    int a[] = {1, 3, 5, 4, 2};
    next_permutation(a, 5);
    int e[] = {1, 4, 2, 3, 5};
    for (int i = 0; i < 5; i++) assert(a[i] == e[i]);

    int b[] = {3, 2, 1};
    assert(!next_permutation(b, 3) && b[0] == 1 && b[2] == 3);

    /* sorted से शुरू करके, ठीक n! क्रमचयों पर जाना चाहिए (5! = 120) */
    int p[] = {1, 2, 3, 4, 5}, count = 1;
    while (next_permutation(p, 5)) count++;
    assert(count == 120);
    int q[] = {1, 1, 2, 2}, c2 = 1;           /* डुप्लिकेट के साथ: 4!/(2!2!) = 6 */
    while (next_permutation(q, 4)) c2++;
    assert(c2 == 6);
    printf("p22 OK\n");
    return 0;
}
