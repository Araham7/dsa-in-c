/* সমস্যা 30: অ্যারে থেকে সিঙ্গলি লিংকড লিস্ট বানাও (একই ক্রম রেখে),
 *             প্রিন্ট করো, যোগফল আর দৈর্ঘ্য বের করো, তারপর মুক্ত করো।
 *
 * পদ্ধতি: 'tail' পয়েন্টার রাখো যাতে প্রতিটি সংযোজন O(1) হয়।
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
        if (head == NULL) head = tail = nd;     /* প্রথম নোড */
        else { tail->next = nd; tail = nd; }    /* tail-এর পরে জোড়ো, tail সরাও */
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

/* Node** নেয় যাতে পরে কলারের head NULL করতে পারে */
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
    assert(from_array(a, 0) == NULL);           /* খালি অ্যারে -> খালি লিস্ট */
    printf("p30 OK\n");
    return 0;
}
