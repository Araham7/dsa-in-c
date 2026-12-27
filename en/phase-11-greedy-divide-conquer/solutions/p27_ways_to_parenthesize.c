/* Problem 27: All results of an expression with + - * for every way of adding
 *             parentheses.  "2*3-4*5" -> -34, -14, -10, -10, 10  (5 ways)
 * D&C: split at EVERY operator; combine every result of the left part with every
 * result of the right part. Results come out in a fixed order; we sort them for
 * comparison. (Memoising on (lo, hi) turns this into DP - Phase 12.)
 * The number of results is the Catalan number C(ops) - that is what the random
 * test checks (the worked example above checks the actual values).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int nums[12], nops;
static char ops[12];

/* results for the sub-expression nums[lo..hi]; returns count, writes into out (malloc'd) */
static int solve(int lo, int hi, long long **out)
{
    if (lo == hi) { *out = malloc(sizeof(long long)); (*out)[0] = nums[lo]; return 1; }
    long long *res = NULL;
    int n = 0;
    for (int k = lo; k < hi; k++) {                    /* operator k sits between nums[k] and nums[k+1] */
        long long *L, *R;
        int nl = solve(lo, k, &L), nr = solve(k + 1, hi, &R);
        res = realloc(res, (n + nl * nr) * sizeof(long long));
        for (int i = 0; i < nl; i++) for (int j = 0; j < nr; j++)
            res[n++] = ops[k] == '+' ? L[i] + R[j] : ops[k] == '-' ? L[i] - R[j] : L[i] * R[j];
        free(L); free(R);
    }
    *out = res;
    return n;
}

static int cmpll(const void *a, const void *b) { long long x = *(const long long *)a, y = *(const long long *)b; return (x > y) - (x < y); }

int main(void)
{
    nums[0] = 2; nums[1] = 3; nums[2] = 4; nums[3] = 5; ops[0] = '*'; ops[1] = '-'; ops[2] = '*'; nops = 3;
    long long *r;
    int k = solve(0, 3, &r);
    qsort(r, k, sizeof(long long), cmpll);
    long long want[] = {-34, -14, -10, -10, 10};
    assert(k == 5);
    for (int i = 0; i < 5; i++) assert(r[i] == want[i]);
    free(r);
    long long catalan[10] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862};
    for (int it = 0; it < 300; it++) {
        nops = rnd(0, 7);
        for (int i = 0; i <= nops; i++) nums[i] = rnd(0, 9);
        for (int i = 0; i < nops; i++) ops[i] = "+-*"[rnd(0, 2)];
        k = solve(0, nops, &r);
        assert(k == catalan[nops]);
        free(r);
    }
    printf("p27 OK\n");
    return 0;
}
