/* प्रश्न 11: Task scheduler। Tasks अक्षर हैं; हर एक 1 unit लेता है; समान task को
 *             runs के बीच n units का cooldown चाहिए (idle slots अनुमत)।
 *             न्यूनतम कुल समय?
 *   AAABBB, n = 2 -> 8   (A B idle A B idle A B)
 * Counting formula (greedy reasoning): maxf = सबसे ज़्यादा frequency, k = उस frequency वाले
 * tasks की संख्या।  सबसे ज़्यादा आने वाला task लंबाई n+1 के maxf-1 "frames" बनाता है
 * साथ में k tasks की एक आख़िरी row:
 *     answer = max(total tasks, (maxf - 1) * (n + 1) + k)
 * एक simulation से जाँचा जो हर time unit पर सबसे ज़्यादा बची copies वाला AVAILABLE task
 * चलाता है (heap-style greedy), और छोटे मामलों पर सभी schedules पर
 * brute force से।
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

/* exact: memo-less DFS से हर choice (idle समेत) आज़माएँ; सिर्फ़ छोटे inputs */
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
    if (!any) brute(f, ready, left, time + 1, n, nt);   /* idle सिर्फ़ तब जब कुछ ready न हो */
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
