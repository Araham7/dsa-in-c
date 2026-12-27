/* Problem 30: Build a singly linked list from an array (keep the same order),
 *             print it, compute the sum and length, then free it.
 *
 * Approach: keep a 'tail' pointer so each append is O(1).
 *   arr = {3, 1, 4}  ->  3 -> 1 -> 4 -> NULL
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct node {
    int data;
    struct node *next;
} Node;

Node *from_array(const int *a, int n)
{
    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        Node *nd = malloc(sizeof *nd);
        if (!nd) exit(1);
        nd->data = a[i];
        nd->next = NULL;
        if (head == NULL) head = tail = nd;     /* first node */
        else { tail->next = nd; tail = nd; }    /* link after tail, move tail */
    }
    return head;
}

void print_list(const Node *h)
{
    for (; h; h = h->next) printf("%d -> ", h->data);
    printf("NULL\n");
}

int list_sum(const Node *h)    { int s = 0; for (; h; h = h->next) s += h->data; return s; }
int list_length(const Node *h) { int c = 0; for (; h; h = h->next) c++;          return c; }

/* takes Node** so it can set the caller's head to NULL afterwards */
void free_list(Node **head)
{
    Node *cur = *head;
    while (cur) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

int main(void)
{
    int a[] = {3, 1, 4, 1, 5};
    Node *h = from_array(a, 5);
    print_list(h);
    assert(list_length(h) == 5 && list_sum(h) == 14);
    assert(h->data == 3 && h->next->next->data == 4);
    free_list(&h);
    assert(h == NULL);
    assert(from_array(a, 0) == NULL);           /* empty array -> empty list */
    printf("p30 OK\n");
    return 0;
}
