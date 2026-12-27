/* Problem 27: Capacity k ka circular DEQUE design karo:
 *   insert_front, insert_last, delete_front, delete_last, get_front, get_rear.
 * head ko peeche le jaana: head = (head - 1 + k) % k  (k jodo taaki kabhi negative na ho).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int *a; int k, head, count; } DQ;

DQ *dq_new(int k) { DQ *d = malloc(sizeof *d); d->a = malloc(k * sizeof(int)); d->k = k; d->head = d->count = 0; return d; }
void dq_free(DQ *d) { free(d->a); free(d); }
int ins_front(DQ *d, int x) { if (d->count == d->k) return 0; d->head = (d->head - 1 + d->k) % d->k; d->a[d->head] = x; d->count++; return 1; }
int ins_last(DQ *d, int x)  { if (d->count == d->k) return 0; d->a[(d->head + d->count) % d->k] = x; d->count++; return 1; }
int del_front(DQ *d) { if (!d->count) return 0; d->head = (d->head + 1) % d->k; d->count--; return 1; }
int del_last(DQ *d)  { if (!d->count) return 0; d->count--; return 1; }
int get_front(const DQ *d) { return d->count ? d->a[d->head] : -1; }
int get_rear(const DQ *d)  { return d->count ? d->a[(d->head + d->count - 1) % d->k] : -1; }

int main(void)
{
    for (int t = 0; t < 50; t++) {
        int k = rnd(1, 16), ref[16], n = 0;
        DQ *d = dq_new(k);
        for (int s = 0; s < 3000; s++) {
            int op = rnd(0, 3), v = rnd(0, 999), ok;
            if (op == 0) { ok = ins_front(d, v); assert(ok == (n < k)); if (ok) { for (int i = n; i > 0; i--) ref[i] = ref[i - 1]; ref[0] = v; n++; } }
            if (op == 1) { ok = ins_last(d, v);  assert(ok == (n < k)); if (ok) ref[n++] = v; }
            if (op == 2) { ok = del_front(d);    assert(ok == (n > 0)); if (ok) { for (int i = 1; i < n; i++) ref[i - 1] = ref[i]; n--; } }
            if (op == 3) { ok = del_last(d);     assert(ok == (n > 0)); if (ok) n--; }
            assert(get_front(d) == (n ? ref[0] : -1) && get_rear(d) == (n ? ref[n - 1] : -1));
        }
        dq_free(d);
    }
    printf("p27 OK\n");
    return 0;
}
