/* Problem 34: Node delete karo jab aapko SIRF us node ka pointer diya gaya ho (head
 *             nahi), aur woh aakhri node nahi hai.
 *   [4,5,1,9], node 5 delete karo -> [4,1,9]
 * Hum predecessor tak nahi pahunch sakte. Trick: AGLE node ki value is
 * node mein copy karo, phir uski jagah agla node delete karo.
 * (Note: ye node ki pehchaan badal deta hai - 'next' node ka koi aur pointer
 * ab latakta. Isliye ye sirf aakhri-node-chhodkar wale case mein chalta hai
 * aur ise ek trick maana jaata hai, saamanya technique nahi.)
 */
#include <assert.h>
#include "list_util.h"

void delete_node(Node *node)
{
    Node *nx = node->next;          /* maujood hona chahiye */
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
