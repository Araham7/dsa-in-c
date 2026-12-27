/* Example 01: "Greedy" ka matlab - aur yeh kab FAIL hota hai.
 *
 * Greedy = har kadam par woh choice lo jo ABHI best lagti hai, use kabhi undo mat karo.
 * Sabse kam coins se chhutta dena: hamesha SABSE BADA coin lo jo fit ho.
 *   Indian paisa {1, 2, 5, 10, 20, 50, 100, 200, 500, 2000}: greedy OPTIMAL hai
 *   ("canonical" coin system).
 *   Coins {1, 3, 4}, amount 6: greedy 4 + 1 + 1 = 3 coins leta hai, par 3 + 3 = 2 coins.
 * Asli zindagi: chhutta dene wala dukaandaar apne aap pehle sabse bada note leta hai.
 * Seekh: greedy algorithm ko PROOF chahiye (ya kam se kam brute-force check).
 * Yahan 3000 tak ki har amount exact jawab (DP, Phase 12 ki jhalak) se jaanchi gayi hai.
 */
#include <stdio.h>
#include <assert.h>

int greedy_coins(const int *c, int k, int amount)      /* c ghatte kram mein sorted */
{
    int count = 0;
    for (int i = 0; i < k && amount > 0; i++) { count += amount / c[i]; amount %= c[i]; }
    return amount == 0 ? count : -1;
}

int exact_coins(const int *c, int k, int amount)       /* DP: best[a] = a ke liye sabse kam coins */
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
