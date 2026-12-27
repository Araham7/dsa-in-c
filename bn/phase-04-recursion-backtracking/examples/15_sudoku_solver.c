/*
 * 15_sudoku_solver.c
 * ------------------
 * বিষয় : Backtracking দিয়ে Sudoku।
 *
 *   একটি ফাঁকা ঘর খোঁজো; 1..9 অঙ্ক চেষ্টা করো যা সারি/কলাম/box নিয়ম না ভাঙে;
 *   বসাও, recurse করো; recursion ব্যর্থ হলে মুছে পরের অঙ্ক চেষ্টা করো।
 *   কোনো অঙ্ক কাজ না করলে ব্যর্থতা ফেরত দাও -> কলার তার বিকল্প বদলায়।
 *
 * এখানে ব্যবহৃত গতিবর্ধক:
 *   - bitmask row_used[r], col_used[c], box_used[b] "d কি চলবে?"
 *     যাচাইকে O(1) করে
 *   - সবসময় সবচেয়ে কম বিকল্পের ফাঁকা ঘর আগে ভরো (MRV heuristic):
 *     এটা দ্রুত ব্যর্থ হয় আর search tree বিপুলভাবে prune করে।
 */

#include <stdio.h>
#include <assert.h>

static int g[9][9];
static int row_used[9], col_used[9], box_used[9];   /* bit d set = অঙ্ক d ব্যবহৃত */

static int box(int r, int c) { return (r / 3) * 3 + c / 3; }

static void put(int r, int c, int d)   { g[r][c] = d; row_used[r] |= 1 << d; col_used[c] |= 1 << d; box_used[box(r, c)] |= 1 << d; }
static void erase(int r, int c, int d) { g[r][c] = 0; row_used[r] &= ~(1 << d); col_used[c] &= ~(1 << d); box_used[box(r, c)] &= ~(1 << d); }

int solve(void)
{
    int br = -1, bc = -1, best = 10;
    for (int r = 0; r < 9; r++)                   /* সবচেয়ে সীমাবদ্ধ ফাঁকা ঘর খোঁজো */
        for (int c = 0; c < 9; c++) {
            if (g[r][c]) continue;
            int used = row_used[r] | col_used[c] | box_used[box(r, c)];
            int options = 9 - __builtin_popcount(used >> 1);
            if (options < best) { best = options; br = r; bc = c; }
        }
    if (br < 0) return 1;                          /* কোনো ফাঁকা ঘর নেই: সমাধান হয়েছে */
    int used = row_used[br] | col_used[bc] | box_used[box(br, bc)];
    for (int d = 1; d <= 9; d++) {
        if (used & (1 << d)) continue;
        put(br, bc, d);                            /* বাছো  */
        if (solve()) return 1;                     /* explore */
        erase(br, bc, d);                          /* un-choose */
    }
    return 0;                                      /* কানাগলি */
}

int valid_solution(void)
{
    for (int i = 0; i < 9; i++) {
        int r = 0, c = 0, b = 0;
        for (int j = 0; j < 9; j++) {
            r |= 1 << g[i][j];
            c |= 1 << g[j][i];
            b |= 1 << g[(i / 3) * 3 + j / 3][(i % 3) * 3 + j % 3];
        }
        if (r != 0x3FE || c != 0x3FE || b != 0x3FE) return 0;   /* বিট 1..9 সেট */
    }
    return 1;
}

int main(void)
{
    const char *puzzle =
        "530070000" "600195000" "098000060"
        "800060003" "400803001" "700020006"
        "060000280" "000419005" "000080079";
    for (int i = 0; i < 81; i++) {
        int d = puzzle[i] - '0';
        if (d) put(i / 9, i % 9, d);
    }
    assert(solve());
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) printf("%d%s", g[r][c], c % 3 == 2 && c < 8 ? " | " : " ");
        printf("\n");
        if (r % 3 == 2 && r < 8) printf("------+-------+------\n");
    }
    assert(valid_solution());
    return 0;
}
