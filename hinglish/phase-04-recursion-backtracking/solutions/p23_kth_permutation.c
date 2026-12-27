/* Problem 23: Baaki banaaye BINA 1..n ka k-th permutation (1-based, lexicographic).
 *             generating the others.   n = 3, k = 3 -> "213"
 * Har digit se shuru hone wale (n-1)! permutations hain. Isliye pehla digit
 * (k-1) / (n-1)! -th na use kiya digit hai; bache digits par k' = (k-1) % (n-1)! + 1
 * ke saath aage badho. Recursive, O(n^2).
 * n <= 7 ke liye poore backtracking enumeration se verify kiya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static long long fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }

void kth(char *digits, int n, long long k, char *out)
{
    if (n == 0) { *out = '\0'; return; }
    long long block = fact(n - 1);
    int idx = (int)((k - 1) / block);                  /* kaunsa digit pehle aata hai */
    *out = digits[idx];
    memmove(digits + idx, digits + idx + 1, n - idx);  /* use hatao ('\0' rehta hai) */
    kth(digits, n - 1, (k - 1) % block + 1, out + 1);
}

static char all[5040][8];
static int cnt;
void enumerate(const char *s, int n, char *cur, int pos, int *used)
{
    if (pos == n) { cur[n] = 0; strcpy(all[cnt++], cur); return; }
    for (int i = 0; i < n; i++) if (!used[i]) { used[i] = 1; cur[pos] = s[i]; enumerate(s, n, cur, pos + 1, used); used[i] = 0; }
}

int main(void)
{
    char d[16], out[16];
    strcpy(d, "123"); kth(d, 3, 3, out); assert(strcmp(out, "213") == 0);
    strcpy(d, "1234"); kth(d, 4, 9, out); assert(strcmp(out, "2314") == 0);
    for (int n = 1; n <= 7; n++) {
        char base[8], cur[8];
        int used[8] = {0};
        for (int i = 0; i < n; i++) base[i] = (char)('1' + i);
        base[n] = 0;
        cnt = 0;
        enumerate(base, n, cur, 0, used);
        for (int k = 1; k <= cnt; k++) {
            strcpy(d, base);
            kth(d, n, k, out);
            assert(strcmp(out, all[k - 1]) == 0);
        }
    }
    printf("p23 OK\n");
    return 0;
}
