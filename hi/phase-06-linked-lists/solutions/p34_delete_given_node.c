/* प्रश्न 34: Node delete करें जब आपको सिर्फ़ उस node का पॉइंटर दिया गया हो (head
 *             नहीं), और वह आख़िरी node नहीं है।
 *   [4,5,1,9], node 5 delete करें -> [4,1,9]
 * हम predecessor तक नहीं पहुँच सकते। तरकीब: अगले node का मान इस
 * node में कॉपी करें, फिर उसकी बजाय अगला node delete करें।
 * (Note: यह node की पहचान बदल देता है - 'next' node का कोई और पॉइंटर
 * अब लटकता। इसलिए यह सिर्फ़ आख़िरी-node-छोड़कर वाले मामले में चलता है
 * और इसे एक तरकीब माना जाता है, सामान्य तकनीक नहीं।)
 */
#include <assert.h>
#include "list_util.h"

void delete_node(Node *node)
{
    Node *nx = node->next;          /* मौजूद होना चाहिए */
    node->data = nx->data;
    node->next = nx->next;
    free(nx);
}

int main(void)
{
    int a[] = {4, 5, 1, 9}, e[] = {4, 1, 9};
    Node *h = from_array(a, 4);
    delete_node(h->next);
    assert(equals_array(h, e, 3));
    free_list(&h);
    int b[30], w[30];
    for (int n = 2; n <= 30; n++)
        for (int k = 0; k < n - 1; k++) {
            for (int i = 0; i < n; i++) b[i] = i * 7;
            int m = 0;
            for (int i = 0; i < n; i++) if (i != k) w[m++] = b[i];
            h = from_array(b, n);
            Node *target = h;
            for (int i = 0; i < k; i++) target = target->next;
            delete_node(target);
            assert(equals_array(h, w, m));
            free_list(&h);
        }
    printf("p34 OK\n");
    return 0;
}
