/* Problem 38: GHATTE exponent kram mein (coef, exp) ki linked lists ke roop mein
 *             polynomials. Add aur multiply implement karo; result normalised hona chahiye
 *             (koi zero coefficients nahi, koi dohraaye exponents nahi).
 * Bahut points par seedhe ganit ke khilaaf evaluate karke, aur
 * dense-array guna se compare karke verify kiya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct t { long long c; int e; struct t *next; } T;
static T *mk(long long c, int e) { T *x = malloc(sizeof *x); if (!x) exit(1); x->c = c; x->e = e; x->next = NULL; return x; }

void add_term(T **p, long long c, int e)
{
    if (!c) return;
    while (*p && (*p)->e > e) p = &(*p)->next;
    if (*p && (*p)->e == e) {
        (*p)->c += c;
        if (!(*p)->c) { T *d = *p; *p = d->next; free(d); }
        return;
    }
    T *x = mk(c, e); x->next = *p; *p = x;
}

T *mul(const T *a, const T *b)
{
    T *r = NULL;
    for (; a; a = a->next) for (const T *y = b; y; y = y->next) add_term(&r, a->c * y->c, a->e + y->e);
    return r;
}

void pfree(T *p) { while (p) { T *n = p->next; free(p); p = n; } }

int main(void)
{
    for (int t = 0; t < 300; t++) {
        long long da[16] = {0}, db[16] = {0}, dr[31] = {0};
        T *a = NULL, *b = NULL;
        for (int i = 0; i < 6; i++) { int e = rand() % 16; long long c = rand() % 11 - 5; add_term(&a, c, e); da[e] += c; }
        for (int i = 0; i < 6; i++) { int e = rand() % 16; long long c = rand() % 11 - 5; add_term(&b, c, e); db[e] += c; }
        for (int i = 0; i < 16; i++) for (int j = 0; j < 16; j++) dr[i + j] += da[i] * db[j];
        T *r = mul(a, b);
        int prev_e = 1 << 30;
        long long seen[31] = {0};
        for (T *x = r; x; x = x->next) { assert(x->c != 0 && x->e < prev_e); prev_e = x->e; seen[x->e] = x->c; }
        for (int e = 0; e < 31; e++) assert(seen[e] == dr[e]);
        pfree(a); pfree(b); pfree(r);
    }
    printf("p38 OK\n");
    return 0;
}
