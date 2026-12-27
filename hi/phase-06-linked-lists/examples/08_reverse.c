/*
 * 08_reverse.c
 * ------------
 * विषय : Linked list उलटना - सबसे ज़्यादा पूछा जाने वाला linked-list प्रश्न।
 *
 * Iterative, तीन पॉइंटर (O(n) समय, O(1) स्थान):
 *   prev = NULL, cur = head
 *   while cur:
 *       next = cur->next      बाकी list सहेजें
 *       cur->next = prev      यह तीर पलटें
 *       prev = cur            आगे बढ़ें
 *       cur = next
 *   head = prev
 *
 *   NULL   1 -> 2 -> 3          NULL <- 1    2 -> 3        NULL <- 1 <- 2    3
 *   prev  cur                   prev  cur                         prev  cur
 *
 * Recursive: बाकी उलटें, फिर अगले node को वापस मेरी ओर point कराएँ।
 */

#include <assert.h>
#include "list_util.h"

Node *reverse_iter(Node *head)
{
    Node *prev = NULL, *cur = head;
    while (cur) {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

Node *reverse_rec(Node *head)
{
    if (!head || !head->next) return head;      /* 0 या 1 node: पहले से उल्टा */
    Node *new_head = reverse_rec(head->next);   /* मेरे बाद सब उलटें */
    head->next->next = head;                    /* मेरा पुराना next अब वापस मेरी ओर point करता है */
    head->next = NULL;                          /* मैं नया आख़िरी node हूँ */
    return new_head;
}

/* list बदले बिना उल्टा प्रिंट (recursion वापस आते हुए काम करता है) */
void print_reverse(const Node *h)
{
    if (!h) return;
    print_reverse(h->next);
    printf("%d ", h->data);
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    Node *h = from_array(a, 5);
    printf("printed backwards: "); print_reverse(h); printf("\n");
    h = reverse_iter(h);
    print_list(h);
    int r[] = {5, 4, 3, 2, 1};
    assert(equals_array(h, r, 5));
    h = reverse_rec(h);
    assert(equals_array(h, a, 5));
    free_list(&h);

    assert(reverse_iter(NULL) == NULL);
    Node *one = new_node(7);
    assert(reverse_rec(one) == one && one->next == NULL);
    free(one);
    return 0;
}
