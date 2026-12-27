/* प्रश्न 08: COMPLETE binary tree के nodes O(n) से तेज़ गिनें।
 * एक node पर, सबसे बाईं depth और सबसे दाईं depth मापें (बस edges पर
 * चलकर, O(log n))। अगर बराबर हैं, subtree PERFECT है: 2^h - 1 nodes,
 * अंदर देखने की ज़रूरत नहीं। वरना दोनों children में recurse करें; उनमें से एक
 * हमेशा perfect होता है, इसलिए recursion सिर्फ़ एक path का पालन करती है।  O(log^2 n)।
 * हर आकार 0..1100 के complete trees पर O(n) count से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

int count_complete(const Node *t)
{
    if (!t) return 0;
    int hl = 0, hr = 0;
    for (const Node *p = t; p; p = p->left) hl++;
    for (const Node *p = t; p; p = p->right) hr++;
    if (hl == hr) return (1 << hl) - 1;                /* perfect tree */
    return 1 + count_complete(t->left) + count_complete(t->right);
}

int main(void)
{
    int *a = malloc(1100 * sizeof(int));
    for (int i = 0; i < 1100; i++) a[i] = i;
    for (int n = 0; n <= 1100; n++) {                  /* पहले n level-order slots, कोई ख़ाली जगह नहीं = complete */
        Node *t = tree_from_level(a, n);
        assert(count_complete(t) == n && tree_size(t) == n);
        tree_free(t);
    }
    free(a);
    printf("p08 OK\n");
    return 0;
}
