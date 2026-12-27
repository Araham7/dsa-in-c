/* प्रश्न 11: Last stone weight II। दो पत्थर x <= y तोड़ें: बराबर हों तो दोनों ग़ायब,
 *             वरना एक पत्थर y - x बचता है। आख़िरी पत्थर का सबसे छोटा संभव वज़न
 *             क्या है (कोई न हो तो 0)?
 * छिपी structure: आख़िरी वज़न पत्थरों के दो groups (signs + और -) में किसी split के लिए
 * |sum(A) - sum(B)| है, और हर split हासिल किया जा सकता है। तो यह
 * "closest partition" प्रश्न है: total/2 से छोटा या बराबर सबसे बड़ा subset sum।
 * हर smashing क्रम को simulate करने वाले brute force से जाँचा (छोटा n)।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int last_stone(const int *a, int n)
{
    int S = 0;
    char can[3001] = {0};
    for (int i = 0; i < n; i++) S += a[i];
    can[0] = 1;
    for (int i = 0; i < n; i++) for (int s = S / 2; s >= a[i]; s--) if (can[s - a[i]]) can[s] = 1;
    for (int s = S / 2; s >= 0; s--) if (can[s]) return S - 2 * s;
    return S;
}

static int best;
static void smash(int *a, int n)                       /* हर कदम पर हर जोड़ी आज़माएँ */
{
    if (n <= 1) { int w = n ? a[0] : 0; if (w < best) best = w; return; }
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        int b[8], m = 0;
        for (int k = 0; k < n; k++) if (k != i && k != j) b[m++] = a[k];
        int d = a[i] > a[j] ? a[i] - a[j] : a[j] - a[i];
        if (d) b[m++] = d;
        smash(b, m);
    }
}

int main(void)
{
    int a[] = {2, 7, 4, 1, 8, 1};
    assert(last_stone(a, 6) == 1);
    int x[8], y[8];
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 6);
        for (int i = 0; i < n; i++) x[i] = y[i] = rnd(1, 20);
        best = 1 << 30;
        smash(y, n);
        assert(last_stone(x, n) == best);
    }
    printf("p11 OK\n");
    return 0;
}
