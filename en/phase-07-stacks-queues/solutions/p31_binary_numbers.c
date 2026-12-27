/* Problem 31: Generate binary representations of 1..n using a queue:
 *   start with "1"; repeatedly dequeue s, output it, enqueue s+"0" and s+"1".
 *   (This is BFS on the infinite binary tree whose level order = 1,2,3,...)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MAXN 1024
static char q[2 * MAXN + 2][16];

void gen_binary(int n, char out[][16])
{
    int head = 0, tail = 0;
    strcpy(q[tail++], "1");
    for (int i = 0; i < n; i++) {
        strcpy(out[i], q[head++]);
        snprintf(q[tail++], 16, "%s0", out[i]);
        snprintf(q[tail++], 16, "%s1", out[i]);
    }
}

int main(void)
{
    static char out[MAXN][16];
    gen_binary(MAXN, out);
    assert(strcmp(out[0], "1") == 0 && strcmp(out[4], "101") == 0);
    for (int i = 0; i < MAXN; i++) {                 /* compare with direct conversion */
        char want[16]; int v = i + 1, k = 0; char tmp[16];
        while (v) { tmp[k++] = (char)('0' + (v & 1)); v >>= 1; }
        for (int j = 0; j < k; j++) want[j] = tmp[k - 1 - j];
        want[k] = '\0';
        assert(strcmp(out[i], want) == 0);
    }
    printf("p31 OK\n");
    return 0;
}
