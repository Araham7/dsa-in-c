/* সমস্যা 34: Node delete করো যখন শুধু সেই node-এর পয়েন্টার দেওয়া (head
 *             নয়), আর এটি শেষ node নয়।
 *   [4,5,1,9], node 5 delete করো -> [4,1,9]
 * Predecessor-এ পৌঁছানো যায় না। কৌশল: পরের node-এর মান এই
 * node-এ কপি করো, তারপর বদলে পরের node delete করো।
 * (Note: এটি node-এর পরিচয় বদলায় - 'next' node-এর অন্য কোনো পয়েন্টার
 * এখন ঝুলে যাবে। তাই এটা শুধু শেষ-node-বাদে ক্ষেত্রে চলে
 * আর একে কৌশল ধরা হয়, সাধারণ পদ্ধতি নয়।)
 */
#include <assert.h>
#include "list_util.h"

void delete_node(Node *node)
{
    Node *nx = node->next;          /* থাকতেই হবে */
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
