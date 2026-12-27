/* प्रश्न 29: कई पहेलियों पर परखा Sudoku solver, एक बहुत कठिन वाली समेत
 *             (साधारण backtracking के ख़िलाफ़ डिज़ाइन किया), और एक न हल होने वाला ग्रिड।
 * उदाहरण 15 की तरह bitmasks + most-constrained-cell-first (MRV) इस्तेमाल करता है।
 * यह भी जाँचता है कि समाधान हर मूल clue रखता है।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static int g[81], rowm[9], colm[9], boxm[9];
static long long nodes;

static int bx(int i) { return (i / 27) * 3 + (i % 9) / 3; }
static void put(int i, int d) { g[i] = d; rowm[i / 9] |= 1 << d; colm[i % 9] |= 1 << d; boxm[bx(i)] |= 1 << d; }
static void del(int i, int d) { g[i] = 0; rowm[i / 9] &= ~(1 << d); colm[i % 9] &= ~(1 << d); boxm[bx(i)] &= ~(1 << d); }

int solve(void)
{
    nodes++;
    int best = -1, bestc = 10, bestused = 0;
    for (int i = 0; i < 81; i++) {
        if (g[i]) continue;
        int used = rowm[i / 9] | colm[i % 9] | boxm[bx(i)];
        int c = 9 - __builtin_popcount(used & 0x3FE);
        if (c < bestc) { bestc = c; best = i; bestused = used; if (c <= 1) break; }
    }
    if (best < 0) return 1;
    for (int d = 1; d <= 9; d++) {
        if (bestused & (1 << d)) continue;
        put(best, d);
        if (solve()) return 1;
        del(best, d);
    }
    return 0;
}

int load(const char *s)
{
    memset(g, 0, sizeof g); memset(rowm, 0, sizeof rowm); memset(colm, 0, sizeof colm); memset(boxm, 0, sizeof boxm);
    for (int i = 0; i < 81; i++) {
        int d = (s[i] == '.') ? 0 : s[i] - '0';
        if (!d) continue;
        int used = rowm[i / 9] | colm[i % 9] | boxm[bx(i)];
        if (used & (1 << d)) return 0;              /* clues पहले से टकराते हैं */
        put(i, d);
    }
    return 1;
}

int valid(const char *s)
{
    for (int i = 0; i < 81; i++) if (s[i] != '.' && s[i] - '0' != g[i]) return 0;   /* clues रखे गए */
    for (int k = 0; k < 9; k++) if (rowm[k] != 0x3FE || colm[k] != 0x3FE || boxm[k] != 0x3FE) return 0;
    return 1;
}

int main(void)
{
    const char *puzzles[] = {
        "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79",
        "8..........36......7..9.2...5...7.......457.....1...3...1....68..85...1..9....4..",   /* "दुनिया की सबसे कठिन" */
        "..............3.85..1.2.......5.7.....4...1...9.......5......73..2.1........4...9",   /* brute-force विरोधी */
    };
    for (int p = 0; p < 3; p++) {
        assert(load(puzzles[p]));
        nodes = 0;
        assert(solve());
        assert(valid(puzzles[p]));
        printf("puzzle %d solved, %lld search nodes\n", p + 1, nodes);
    }
    const char *bad = "11...............................................................................";
    assert(!load(bad));                             /* एक पंक्ति में दो 1: अस्वीकृत */
    printf("p29 OK\n");
    return 0;
}
