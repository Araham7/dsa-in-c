/* प्रश्न 35: ऐसी linked list की deep-copy करें जहाँ हर node का एक 'random'
 *             pointer भी है जो list के किसी भी node (या NULL) की ओर है।
 * Hash map: पुराना node address -> नया node address।
 *   pass 1: हर node की copy बनाएँ, map[old] = new
 *   pass 2: new->next = map[old->next], new->random = map[old->random]
 * Pointers बस संख्याएँ हैं, इसलिए अच्छी hash keys बनते हैं ((uintptr_t)p)।
 * (Copies को interleave करने वाली बिना-अतिरिक्त-मेमोरी तरकीब भी है; map वाला संस्करण
 * याद रखने वाला है।)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

typedef struct RNode { int val; struct RNode *next, *random; } RNode;

RNode *copy_random_list(RNode *head)
{
    HMap *m = hm_new(16);
    for (RNode *p = head; p; p = p->next) {
        RNode *c = malloc(sizeof *c);
        c->val = p->val;
        hm_put(m, (long long)(uintptr_t)p, (long long)(uintptr_t)c);
    }
    hm_put(m, 0, 0);                                     /* NULL, NULL पर map होता है */
    for (RNode *p = head; p; p = p->next) {
        RNode *c = (RNode *)(uintptr_t)hm_get_or(m, (long long)(uintptr_t)p, 0);
        c->next = (RNode *)(uintptr_t)hm_get_or(m, (long long)(uintptr_t)p->next, 0);
        c->random = (RNode *)(uintptr_t)hm_get_or(m, (long long)(uintptr_t)p->random, 0);
    }
    RNode *res = (RNode *)(uintptr_t)hm_get_or(m, (long long)(uintptr_t)head, 0);
    hm_free(m);
    return res;
}

int main(void)
{
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 200);
        RNode **a = malloc((n + 1) * sizeof *a);
        for (int i = 0; i < n; i++) { a[i] = malloc(sizeof(RNode)); a[i]->val = rnd(0, 99); }
        for (int i = 0; i < n; i++) { a[i]->next = i + 1 < n ? a[i + 1] : NULL; int r = rnd(-1, n - 1); a[i]->random = r < 0 ? NULL : a[r]; }
        RNode *c = copy_random_list(n ? a[0] : NULL);
        RNode **b = malloc((n + 1) * sizeof *b);
        int i = 0;
        for (RNode *p = c; p; p = p->next) b[i++] = p;
        assert(i == n);
        for (int k = 0; k < n; k++) {
            assert(b[k] != a[k] && b[k]->val == a[k]->val);       /* असली copy, समान मान */
            if (!a[k]->random) assert(!b[k]->random);
            else {
                int r = 0;
                while (a[r] != a[k]->random) r++;
                assert(b[k]->random == b[r]);                      /* COPY की ओर point करता है, समान स्थान */
            }
        }
        for (int k = 0; k < n; k++) { free(a[k]); free(b[k]); }
        free(a); free(b);
    }
    printf("p35 OK\n");
    return 0;
}
