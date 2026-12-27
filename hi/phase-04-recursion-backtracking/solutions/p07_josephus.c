/* प्रश्न 07: Josephus समस्या। घेरे में n लोग (0..n-1 क्रमांकित); हर
 *             k-वाँ व्यक्ति हटाया जाता है; कौन बचता है?
 *   J(1, k) = 0
 *   J(n, k) = (J(n-1, k) + k) % n
 * क्यों: पहले हटाने के बाद, बचे n-1 लोग एक नया घेरा बनाते हैं
 * जो k स्थान बाद शुरू होता है; छोटे उत्तर को k से वापस खिसकाएँ।
 * सीधे simulation से जाँचा।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int josephus(int n, int k) { return n == 1 ? 0 : (josephus(n - 1, k) + k) % n; }

int simulate(int n, int k)
{
    int *alive = malloc(n * sizeof *alive), cnt = n, pos = 0;
    if (!alive) return -1;
    for (int i = 0; i < n; i++) alive[i] = i;
    while (cnt > 1) {
        pos = (pos + k - 1) % cnt;                 /* हटाए गए व्यक्ति का index */
        for (int i = pos; i < cnt - 1; i++) alive[i] = alive[i + 1];
        cnt--;
    }
    int s = alive[0];
    free(alive);
    return s;
}

int main(void)
{
    assert(josephus(7, 3) == 3);                  /* प्रसिद्ध: 1-based क्रमांकन में व्यक्ति 4 */
    for (int n = 1; n <= 200; n++)
        for (int k = 1; k <= 10; k++) assert(josephus(n, k) == simulate(n, k));
    printf("n=41, k=3: survivor is position %d (1-based)\np07 OK\n", josephus(41, 3) + 1);
    return 0;
}
