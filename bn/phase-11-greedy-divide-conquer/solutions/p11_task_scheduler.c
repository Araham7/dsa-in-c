/* সমস্যা 11: Task scheduler। Task হলো অক্ষর; প্রতিটি 1 unit নেয়; একই task-এর
 *             run-এর মধ্যে n unit cooldown লাগে (idle slot চলবে)।
 *             ন্যূনতম মোট সময়?
 *   AAABBB, n = 2 -> 8   (A B idle A B idle A B)
 * গণনা সূত্র (greedy যুক্তি): maxf = সর্বোচ্চ frequency, k = সেই frequency-র
 * task-এর সংখ্যা।  সবচেয়ে ঘনঘন task দৈর্ঘ্য n+1-এর maxf-1টি "frame" বানায়
 * সাথে k-টি task-এর একটি শেষ সারি:
 *     answer = max(total tasks, (maxf - 1) * (n + 1) + k)
 * একটি simulation দিয়ে যাচাই যা প্রতিটি time unit-এ সবচেয়ে বেশি বাকি copy-র AVAILABLE task
 * চালায় (heap-style greedy), আর ছোট ক্ষেত্রে সব schedule-এ
 * brute force দিয়ে।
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

/* নির্ভুল: memo-ছাড়া DFS দিয়ে প্রতিটি পছন্দ (idle সহ) চেষ্টা করো; শুধু ছোট input */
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
    if (!any) brute(f, ready, left, time + 1, n, nt);   /* idle শুধু তখন যখন কিছু প্রস্তুত নেই */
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
