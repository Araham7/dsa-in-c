/*
 * 16_polynomial.c
 * ---------------
 * Topic : A classic application - polynomials as linked lists of terms,
 *         kept sorted by DECREASING exponent. Only non-zero terms are stored
 *         (great for sparse polynomials like x^1000 + 1).
 *
 *   3x^4 + 2x^2 - 5   ->   [3,4] -> [2,2] -> [-5,0] -> NULL
 *
 * add: merge the two term lists (like merging sorted lists), adding
 *      coefficients when exponents are equal, dropping zero results.
 * multiply: every term times every term, inserted into the result in order.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct term { int coef, exp; struct term *next; } Term;

static Term *term(int c, int e) { Term *t = malloc(sizeof *t); if (!t) exit(1); t->coef = c; t->exp = e; t->next = NULL; return t; }

/* add c*x^e into a polynomial kept in decreasing exponent order */
void add_term(Term **p, int c, int e)
{
    if (c == 0) return;
    Term **link = p;
    while (*link && (*link)->exp > e) link = &(*link)->next;
    if (*link && (*link)->exp == e) {
        (*link)->coef += c;
        if ((*link)->coef == 0) { Term *dead = *link; *link = dead->next; free(dead); }   /* cancelled */
        return;
    }
    Term *t = term(c, e);
    t->next = *link;
    *link = t;
}

Term *poly_add(const Term *a, const Term *b)
{
    Term *r = NULL;
    for (; a; a = a->next) add_term(&r, a->coef, a->exp);
    for (; b; b = b->next) add_term(&r, b->coef, b->exp);
    return r;
}

Term *poly_mul(const Term *a, const Term *b)
{
    Term *r = NULL;
    for (const Term *x = a; x; x = x->next)
        for (const Term *y = b; y; y = y->next)
            add_term(&r, x->coef * y->coef, x->exp + y->exp);
    return r;
}

long long eval(const Term *p, long long x)
{
    long long s = 0;
    for (; p; p = p->next) { long long v = p->coef; for (int i = 0; i < p->exp; i++) v *= x; s += v; }
    return s;
}

void print_poly(const Term *p)
{
    if (!p) { printf("0\n"); return; }
    for (int first = 1; p; p = p->next, first = 0) {
        printf("%s%d", first ? (p->coef < 0 ? "-" : "") : (p->coef < 0 ? " - " : " + "), abs(p->coef));
        if (p->exp) printf("x^%d", p->exp);
    }
    printf("\n");
}

void free_poly(Term *p) { while (p) { Term *n = p->next; free(p); p = n; } }

int main(void)
{
    Term *a = NULL, *b = NULL;
    add_term(&a, 3, 4); add_term(&a, 2, 2); add_term(&a, -5, 0);      /* 3x^4 + 2x^2 - 5 */
    add_term(&b, 1, 2); add_term(&b, 4, 1); add_term(&b, 5, 0);       /* x^2 + 4x + 5    */
    Term *s = poly_add(a, b), *m = poly_mul(a, b);
    printf("A     = "); print_poly(a);
    printf("B     = "); print_poly(b);
    printf("A + B = "); print_poly(s);
    printf("A * B = "); print_poly(m);
    for (long long x = -5; x <= 5; x++) {
        assert(eval(s, x) == eval(a, x) + eval(b, x));
        assert(eval(m, x) == eval(a, x) * eval(b, x));
    }
    free_poly(a); free_poly(b); free_poly(s); free_poly(m);
    return 0;
}
