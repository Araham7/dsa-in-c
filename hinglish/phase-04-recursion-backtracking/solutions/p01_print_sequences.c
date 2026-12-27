/* Problem 01: Sirf recursion se (koi loop nahi), banao
 *   (a) 1 2 ... n      (b) n ... 2 1      (c) 1 2 ... n ... 2 1  (ek "pahaad")
 * Results ek buffer mein likhe jaate hain taaki test ho sakein.
 * (c) call se pehle AUR baad kaam: n likho, recurse, n phir likho.
 */
#include <stdio.h>
#include <assert.h>

void up(int n, int *out, int *k)   { if (n == 0) return; up(n - 1, out, k); out[(*k)++] = n; }
void down(int n, int *out, int *k) { if (n == 0) return; out[(*k)++] = n; down(n - 1, out, k); }

/* mountain(i, n): i likhta hai, phir andar ka pahaad, phir i dobara (choti ko chhodkar) */
void mountain(int i, int n, int *out, int *k)
{
    out[(*k)++] = i;
    if (i == n) return;                  /* choti ek baar likhi gayi */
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
