/* Problem 22: Skip list ke saath integers ka ordered SET: insert, erase, contains,
 *             aur successor(x) = sabse chhota element >= x (ya "koi nahi").
 * Har node ko random height milti hai (coin flips, p = 1/2, max 16). Search
 * top level se shuru hokar neeche utarta hai - jaise express train lena, phir local.
 * Har operation expected O(log n), koi rotations nahi, koi balancing code nahi.
 * Sorted array se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define MAXLV 16
typedef struct Node { int key, lv; struct Node *next[MAXLV]; } Node;
typedef struct { Node head; int lv; } Skip;

static int rand_level(void) { int l = 1; while (l < MAXLV && rnd(0, 1)) l++; return l; }

/* upd[i] = level i par key < x wala aakhri node bharta hai */
static Node *find_prev(Skip *s, int x, Node **upd)
{
    Node *p = &s->head;
    for (int i = s->lv - 1; i >= 0; i--) { while (p->next[i] && p->next[i]->key < x) p = p->next[i]; upd[i] = p; }
    return p->next[0];                                 /* key >= x wala pehla node */
}
int sk_contains(Skip *s, int x) { Node *u[MAXLV]; Node *n = find_prev(s, x, u); return n && n->key == x; }
int sk_succ(Skip *s, int x, int *out) { Node *u[MAXLV]; Node *n = find_prev(s, x, u); if (!n) return 0; *out = n->key; return 1; }
int sk_insert(Skip *s, int x)
{
    Node *u[MAXLV], *n = find_prev(s, x, u);
    if (n && n->key == x) return 0;
    int l = rand_level();
    for (int i = s->lv; i < l; i++) u[i] = &s->head;
    if (l > s->lv) s->lv = l;
    n = malloc(sizeof(Node)); n->key = x; n->lv = l;
    for (int i = 0; i < l; i++) { n->next[i] = u[i]->next[i]; u[i]->next[i] = n; }   /* har level par splice in karo */
    return 1;
}
int sk_erase(Skip *s, int x)
{
    Node *u[MAXLV], *n = find_prev(s, x, u);
    if (!n || n->key != x) return 0;
    for (int i = 0; i < n->lv; i++) u[i]->next[i] = n->next[i];
    free(n);
    while (s->lv > 1 && !s->head.next[s->lv - 1]) s->lv--;
    return 1;
}
void sk_free(Skip *s) { Node *p = s->head.next[0]; while (p) { Node *q = p->next[0]; free(p); p = q; } }

int main(void)
{
    static int arr[20000];
    int n = 0;
    Skip s = {{0, MAXLV, {0}}, 1};
    for (int op = 0; op < 200000; op++) {
        int t = rnd(0, 3), x = rnd(0, 3000);
        int pos = 0; while (pos < n && arr[pos] < x) pos++;   /* brute: linear position */
        int has = pos < n && arr[pos] == x;
        if (t == 0) { assert(sk_insert(&s, x) == !has); if (!has) { for (int i = n; i > pos; i--) arr[i] = arr[i - 1]; arr[pos] = x; n++; } }
        else if (t == 1) { assert(sk_erase(&s, x) == has); if (has) { for (int i = pos; i < n - 1; i++) arr[i] = arr[i + 1]; n--; } }
        else if (t == 2) assert(sk_contains(&s, x) == has);
        else { int out; int r = sk_succ(&s, x, &out); assert(r == (pos < n)); if (r) assert(out == arr[pos]); }
    }
    sk_free(&s);
    printf("p22 OK\n");
    return 0;
}
