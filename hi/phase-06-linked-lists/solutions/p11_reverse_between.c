/* प्रश्न 11: सिर्फ़ स्थान m से n तक के nodes उलटें (1-based, m <= n),
 *             एक पास में।   [1,2,3,4,5], m=2, n=4 -> [1,4,3,2,5]
 * 'before' को node m-1 तक चलाएँ (dummy m = 1 सँभालता है)। फिर बार-बार
 * segment के वर्तमान पहले के बाद वाला node लें और उसे segment के आगे ले जाएँ
 * ("head insertion"): n - m चालें।
 */
#include <assert.h>
#include "list_util.h"

Node *reverse_between(Node *head, int m, int n)
{
    Node dummy = {0, head}, *before = &dummy;
    for (int i = 1; i < m; i++) before = before->next;
    Node *first = before->next;                  /* segment का आख़िरी node बनेगा */
    for (int i = 0; i < n - m; i++) {
        Node *move = first->next;
        first->next = move->next;                /* 'move' को अलग करें */
        move->next = before->next;               /* उसे segment के आगे रखें */
        before->next = move;
    }
    return dummy.next;
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5}, e[] = {1, 4, 3, 2, 5};
    Node *h = reverse_between(from_array(a, 5), 2, 4);
    assert(equals_array(h, e, 5));
    free_list(&h);
    int b[30], w[30];
    for (int len = 1; len <= 30; len++)
        for (int m = 1; m <= len; m++)
            for (int n = m; n <= len; n++) {
                for (int i = 0; i < len; i++) b[i] = w[i] = i;
                for (int i = 0; i <= (n - m) / 2; i++) { int t = w[m - 1 + i]; w[m - 1 + i] = w[n - 1 - i]; w[n - 1 - i] = t; }
                h = reverse_between(from_array(b, len), m, n);
                assert(equals_array(h, w, len));
                free_list(&h);
            }
    printf("p11 OK\n");
    return 0;
}
