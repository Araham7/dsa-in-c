/* Problem 01: Using recursion only (no loops), produce
 *   (a) 1 2 ... n      (b) n ... 2 1      (c) 1 2 ... n ... 2 1  (a "mountain")
 * Results are written into a buffer so they can be tested.
 * (c) work before AND after the call: write n, recurse, write n again.
 */
#include <stdio.h>
#include <assert.h>

void up(int n, int *out, int *k)   { if (n == 0) return; up(n - 1, out, k); out[(*k)++] = n; }
void down(int n, int *out, int *k) { if (n == 0) return; out[(*k)++] = n; down(n - 1, out, k); }

/* mountain(i, n): writes i, then the inner mountain, then i again (except the peak) */
void mountain(int i, int n, int *out, int *k)
{
    out[(*k)++] = i;
    if (i == n) return;                  /* peak written once */
    mountain(i + 1, n, out, k);
    out[(*k)++] = i;
}

int main(void)
{
    int out[64], k;
    k = 0; up(5, out, &k);   for (int i = 0; i < 5; i++) assert(out[i] == i + 1);
    k = 0; down(5, out, &k); for (int i = 0; i < 5; i++) assert(out[i] == 5 - i);
    k = 0; mountain(1, 4, out, &k);
    int e[] = {1, 2, 3, 4, 3, 2, 1};
    assert(k == 7);
    for (int i = 0; i < 7; i++) assert(out[i] == e[i]);
    printf("p01 OK\n");
    return 0;
}
