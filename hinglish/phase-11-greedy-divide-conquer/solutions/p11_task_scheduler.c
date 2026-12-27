/* Problem 11: Task scheduler. Tasks letters hain; har ek 1 unit leta hai; SAME task ko
 *             runs ke beech n units ka cooldown chahiye (idle slots allowed).
 *             Minimum kul samay?
 *   AAABBB, n = 2 -> 8   (A B idle A B idle A B)
 * Counting formula (greedy reasoning): maxf = sabse zyada frequency, k = us frequency wale
 * tasks ki sankhya.  Sabse zyada aane wala task lambai n+1 ke maxf-1 "frames" banata hai
 * plus k tasks ki ek aakhri row:
 *     answer = max(total tasks, (maxf - 1) * (n + 1) + k)
 * Ek simulation se jaancha jo har time unit par sabse zyada bache copies wala AVAILABLE task
 * chalata hai (heap-style greedy), aur chhote cases par saare schedules par
 * brute force se.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int least_interval(const char *t, int n)
{
    int f[26] = {0}, total = (int)strlen(t), maxf = 0, k = 0;
    for (int i = 0; i < total; i++) f[t[i] - 'A']++;
    for (int c = 0; c < 26; c++) if (f[c] > maxf) maxf = f[c];
    for (int c = 0; c < 26; c++) k += f[c] == maxf;
    int frames = (maxf - 1) * (n + 1) + k;
    return total > frames ? total : frames;
}

static int simulate(const char *t, int n)
{
    int f[26] = {0}, ready[26] = {0}, left = (int)strlen(t), time = 0;
    for (int i = 0; t[i]; i++) f[t[i] - 'A']++;
    while (left) {
        int best = -1;
        for (int c = 0; c < 26; c++) if (f[c] && ready[c] <= time && (best < 0 || f[c] > f[best])) best = c;
        if (best >= 0) { f[best]--; left--; ready[best] = time + n + 1; }
        time++;
    }
    return time;
}

/* exact: memo-less DFS se har choice (idle samet) try karo; sirf chhote inputs */
static int bestT;
static void brute(int *f, int *ready, int left, int time, int n, int nt)
{
    if (time >= bestT) return;
    if (!left) { bestT = time; return; }
    int any = 0;
    for (int c = 0; c < nt; c++) if (f[c] && ready[c] <= time) {
        any = 1;
        int old = ready[c];
        f[c]--; ready[c] = time + n + 1;
        brute(f, ready, left - 1, time + 1, n, nt);
        f[c]++; ready[c] = old;
    }
    if (!any) brute(f, ready, left, time + 1, n, nt);   /* idle sirf tab jab kuch ready na ho */
}

int main(void)
{
    assert(least_interval("AAABBB", 2) == 8 && least_interval("AAABBB", 0) == 6 && least_interval("AAAAAABCDEFG", 2) == 16);
    char t[30];
    for (int it = 0; it < 3000; it++) {
        int m = rnd(1, 9), n = rnd(0, 4), nt = rnd(1, 4);
        for (int i = 0; i < m; i++) t[i] = (char)('A' + rnd(0, nt - 1));
        t[m] = '\0';
        int f[26] = {0}, ready[26] = {0};
        for (int i = 0; i < m; i++) f[t[i] - 'A']++;
        bestT = 1 << 30;
        brute(f, ready, m, 0, n, nt);
        assert(least_interval(t, n) == bestT && simulate(t, n) == bestT);
    }
    printf("p11 OK\n");
    return 0;
}
