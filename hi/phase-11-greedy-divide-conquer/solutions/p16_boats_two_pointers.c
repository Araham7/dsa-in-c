/* प्रश्न 16: लोगों को बचाने के लिए boats। हर boat अधिकतम 2 लोग और अधिकतम
 *             'limit' kg ले जाती है। न्यूनतम boats? (हर व्यक्ति का वज़न <= limit।)
 * Sorted weights पर two pointers के साथ greedy: सबसे भारी व्यक्ति को किसी
 * boat में जाना ही है; fit हो तो उसे सबसे हल्के के साथ जोड़ें (अगर सबसे हल्का भी
 * fit नहीं होता, तो कोई नहीं होता), वरना अकेला।
 * Brute force से जाँचा: न्यूनतम = n - (fit होने वाली जोड़ियों की अधिकतम matching),
 * सभी pairings recursively आज़माकर निकाला।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int boats(int *w, int n, int limit)
{
    qsort(w, n, sizeof(int), cmp);
    int i = 0, j = n - 1, b = 0;
    while (i <= j) {
        if (i < j && w[i] + w[j] <= limit) i++;        /* सबसे हल्का साथ जाता है */
        j--;                                           /* सबसे भारी हमेशा जाता है */
        b++;
    }
    return b;
}

static int max_pairs(const int *w, int n, int used, int limit)
{
    int i = 0;
    while (i < n && (used >> i & 1)) i++;
    if (i == n) return 0;
    int best = max_pairs(w, n, used | 1 << i, limit);  /* i अकेला जाता है */
    for (int j = i + 1; j < n; j++) if (!(used >> j & 1) && w[i] + w[j] <= limit) {
        int r = 1 + max_pairs(w, n, used | 1 << i | 1 << j, limit);
        if (r > best) best = r;
    }
    return best;
}

int main(void)
{
    int a[] = {3, 2, 2, 1}, b[] = {3, 5, 3, 4};
    assert(boats(a, 4, 3) == 3 && boats(b, 4, 5) == 4);
    int w[12], c[12];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 10), limit = rnd(3, 12);
        for (int i = 0; i < n; i++) w[i] = c[i] = rnd(1, limit);
        assert(boats(w, n, limit) == n - max_pairs(c, n, 0, limit));
    }
    printf("p16 OK\n");
    return 0;
}
