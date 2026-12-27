/* प्रश्न 28: सबसे महत्वपूर्ण अंक पहले सहेजी दो संख्याएँ जोड़ें।
 *   (7 -> 2 -> 4 -> 3) + (5 -> 6 -> 4) = 7 -> 8 -> 0 -> 7      (7243 + 564 = 7807)
 * दोनों इनपुट उलटें, P27 की तरह जोड़ें, परिणाम उलटें, और इनपुट वापस ठीक करें।
 * (Stack-based संस्करण Phase 7 का अभ्यास है।)
 */
#include <assert.h>
#include "list_util.h"

static Node *rev(Node *h) { Node *p = NULL; while (h) { Node *n = h->next; h->next = p; p = h; h = n; } return p; }

Node *add_forward(Node **pa, Node **pb)
{
    Node *a = rev(*pa), *b = rev(*pb);
    Node *res = NULL;                         /* push_front परिणाम को पहले से वापस उल्टा बनाता है */
    int carry = 0;
    for (Node *x = a, *y = b; x || y || carry; ) {
        int s = carry + (x ? x->data : 0) + (y ? y->data : 0);
        Node *n = new_node(s % 10);
        n->next = res; res = n;
        carry = s / 10;
        x = x ? x->next : NULL;
        y = y ? y->next : NULL;
    }
    *pa = rev(a); *pb = rev(b);               /* कॉलर की lists अपरिवर्तित वापस दें */
    return res;
}

static Node *num_to_list(long long x)        /* सबसे महत्वपूर्ण अंक पहले */
{
    Node *h = NULL;
    do { Node *n = new_node((int)(x % 10)); n->next = h; h = n; x /= 10; } while (x);
    return h;
}
static long long list_to_num(const Node *h) { long long v = 0; for (; h; h = h->next) v = v * 10 + h->data; return v; }

int main(void)
{
    for (int t = 0; t < 2000; t++) {
        long long x = (long long)rnd(0, 1000000) * rnd(0, 100000), y = rnd(0, 1000000);
        Node *a = num_to_list(x), *b = num_to_list(y);
        Node *s = add_forward(&a, &b);
        assert(list_to_num(s) == x + y && list_to_num(a) == x && list_to_num(b) == y);
        free_list(&a); free_list(&b); free_list(&s);
    }
    printf("p28 OK\n");
    return 0;
}
