/* Problem 35: Head aur tail wali doubly linked list par DEQUE (double-ended queue):
 *             push_front, push_back, pop_front, pop_back, sab O(1); plus
 *             doubly linked list ka in-place reversal (har node ke prev/next
 *             swap karo, phir head aur tail swap karo).
 * Sahi hone ki jaanch ke liye random operations saadhaaran array par dohraaye jaate hain.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct dn { int v; struct dn *prev, *next; } DN;
typedef struct { DN *head, *tail; int size; } Deque;

static DN *mk(int v) { DN *n = malloc(sizeof *n); if (!n) exit(1); n->v = v; n->prev = n->next = NULL; return n; }

void push_front(Deque *d, int v) { DN *n = mk(v); n->next = d->head; if (d->head) d->head->prev = n; else d->tail = n; d->head = n; d->size++; }
void push_back(Deque *d, int v)  { DN *n = mk(v); n->prev = d->tail; if (d->tail) d->tail->next = n; else d->head = n; d->tail = n; d->size++; }
int pop_front(Deque *d, int *out)
{
    if (!d->head) return 0;
    DN *n = d->head; *out = n->v;
    d->head = n->next;
    if (d->head) d->head->prev = NULL; else d->tail = NULL;
    free(n); d->size--;
    return 1;
}
int pop_back(Deque *d, int *out)
{
    if (!d->tail) return 0;
    DN *n = d->tail; *out = n->v;
    d->tail = n->prev;
    if (d->tail) d->tail->next = NULL; else d->head = NULL;
    free(n); d->size--;
    return 1;
}
void reverse(Deque *d)
{
    for (DN *c = d->head; c; c = c->prev) {      /* swap ke baad, purana 'next' prev mein hai */
        DN *t = c->next; c->next = c->prev; c->prev = t;
    }
    DN *t = d->head; d->head = d->tail; d->tail = t;
}

int main(void)
{
    Deque d = {NULL, NULL, 0};
    int ref[4000], lo = 2000, hi = 2000, v;        /* ref[lo..hi) deque ka pratibimb hai */
    for (int t = 0; t < 20000; t++) {
        int op = rand() % 5, x = rand() % 100;
        if (op == 0 && lo > 0) { push_front(&d, x); ref[--lo] = x; }
        else if (op == 1 && hi < 4000) { push_back(&d, x); ref[hi++] = x; }
        else if (op == 2) { int ok = pop_front(&d, &v); assert(ok == (hi > lo)); if (ok) assert(v == ref[lo++]); }
        else if (op == 3) { int ok = pop_back(&d, &v); assert(ok == (hi > lo)); if (ok) assert(v == ref[--hi]); }
        else {
            reverse(&d);
            for (int l = lo, r = hi - 1; l < r; l++, r--) { int tmp = ref[l]; ref[l] = ref[r]; ref[r] = tmp; }
        }
        assert(d.size == hi - lo);
        if (t % 500 == 0) {                         /* poori structural jaanch */
            int i = lo; DN *prev = NULL;
            for (DN *c = d.head; c; prev = c, c = c->next) assert(c->prev == prev && c->v == ref[i++]);
            assert(prev == d.tail && i == hi);
        }
        if (lo == 0 || hi == 4000) {                 /* mirror array ko phir beech mein lao */
            int n = hi - lo; memmove(ref + 2000 - n / 2, ref + lo, n * sizeof(int)); lo = 2000 - n / 2; hi = lo + n;
        }
    }
    while (pop_front(&d, &v)) ;
    printf("p35 OK\n");
    return 0;
}
