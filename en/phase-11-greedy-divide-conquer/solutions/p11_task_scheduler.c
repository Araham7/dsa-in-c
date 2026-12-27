/* Problem 11: Task scheduler. Tasks are letters; each takes 1 unit; the SAME task
 *             needs a cooldown of n units between runs (idle slots allowed).
 *             Minimum total time?
 *   AAABBB, n = 2 -> 8   (A B idle A B idle A B)
 * Counting formula (greedy reasoning): let maxf = highest frequency, k = number of
 * tasks with that frequency.  The most frequent task forms maxf-1 "frames" of
 * length n+1 plus a last row of k tasks:
 *     answer = max(total tasks, (maxf - 1) * (n + 1) + k)
 * Checked against a simulation that, at each time unit, runs the AVAILABLE task
 * with the most remaining copies (a heap-style greedy), and on small cases against
 * brute force over all schedules.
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

/* exact: try every choice (including idling) with memo-less DFS; tiny inputs only */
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
    if (!any) brute(f, ready, left, time + 1, n, nt);   /* idle only when nothing is ready */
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
