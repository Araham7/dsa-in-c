/* प्रश्न 16: Cycle detect करें (Floyd)। साथ ही: एक "visited marking" विकल्प जो
 *             nodes को कुछ देर मोड़कर वापस ठीक करता है यहाँ अनुमत नहीं -
 *             Floyd को अतिरिक्त मेमोरी नहीं चाहिए और list नहीं बदलता।
 * परीक्षण lists cycles के साथ और बिना बनाई जाती हैं; बाद में list
 * अपरिवर्तित होने की जाँच होती है।
 */
#include <assert.h>
#include "list_util.h"

int has_cycle(const Node *h)
{
    const Node *s = h, *f = h;
    while (f && f->next) {
        s = s->next;
        f = f->next->next;
        if (s == f) return 1;
    }
    return 0;
}

int main(void)
{
    int a[50];
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, 50), pos = rnd(-1, n - 1);
        for (int i = 0; i < n; i++) a[i] = i;
        Node *h = from_array(a, n), *tail = h, *entry = h;
        while (tail->next) tail = tail->next;
        for (int i = 0; i < pos; i++) entry = entry->next;
        if (pos >= 0) tail->next = entry;
        assert(has_cycle(h) == (pos >= 0));
        tail->next = NULL;
        assert(equals_array(h, a, n));           /* अछूता */
        free_list(&h);
    }
    printf("p16 OK\n");
    return 0;
}
