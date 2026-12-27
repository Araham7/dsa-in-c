/* Example 01: What "greedy" means - and when it FAILS.
 *
 * Greedy = at every step take the choice that looks best RIGHT NOW, never undo it.
 * Making change with the fewest coins: always take the LARGEST coin that fits.
 *   Indian money {1, 2, 5, 10, 20, 50, 100, 200, 500, 2000}: greedy is OPTIMAL
 *   ("canonical" coin system).
 *   Coins {1, 3, 4}, amount 6: greedy takes 4 + 1 + 1 = 3 coins, but 3 + 3 = 2 coins.
 * Real life: a shopkeeper giving change instinctively takes the biggest note first.
 * Lesson: a greedy algorithm needs a PROOF (or at least a brute-force check).
 * Here every amount up to 3000 is checked against the exact answer (DP, Phase 12 preview).
 */
#include <stdio.h>
#include <assert.h>

int greedy_coins(const int *c, int k, int amount)      /* c sorted descending */
{
    int count = 0;
    for (int i = 0; i < k && amount > 0; i++) { count += amount / c[i]; amount %= c[i]; }
    return amount == 0 ? count : -1;
}

int exact_coins(const int *c, int k, int amount)       /* DP: best[a] = fewest coins for a */
{
    static int best[5001];
    best[0] = 0;
    for (int a = 1; a <= amount; a++) {
        best[a] = 1 << 29;
        for (int i = 0; i < k; i++) if (c[i] <= a && best[a - c[i]] + 1 < best[a]) best[a] = best[a - c[i]] + 1;
    }
    return best[amount] >= 1 << 29 ? -1 : best[amount];
}

int main(void)
{
    int inr[] = {2000, 500, 200, 100, 50, 20, 10, 5, 2, 1};
    printf("Rs 2888 -> %d notes/coins (greedy)\n", greedy_coins(inr, 10, 2888));
    for (int a = 0; a <= 3000; a++) assert(greedy_coins(inr, 10, a) == exact_coins(inr, 10, a));
    printf("Indian currency: greedy is optimal for every amount 0..3000\n");

    int bad[] = {4, 3, 1};
    printf("coins {1,3,4}, amount 6: greedy %d coins, best %d coins\n", greedy_coins(bad, 3, 6), exact_coins(bad, 3, 6));
    assert(greedy_coins(bad, 3, 6) == 3 && exact_coins(bad, 3, 6) == 2);
    int first_fail = -1;
    for (int a = 0; a <= 100 && first_fail < 0; a++) if (greedy_coins(bad, 3, a) != exact_coins(bad, 3, a)) first_fail = a;
    printf("first amount where greedy fails for {1,3,4}: %d\n", first_fail);
    return 0;
}
