/*
 * 09_largest_rectangle.c
 * ----------------------
 * Topic : Histogram mein sabse bada rectangle - monotonic stack ka showcase.
 *
 *   heights [2 1 5 6 2 3] -> 10 (bars 5 aur 6, chaudaai 2)
 *
 * Har bar ke liye, uski POORI height use karne wala sabse bada rectangle left aur
 * right CHHOTE bar tak phailta hai. BADHTI heights wale indices ka stack rakho.
 * Jab i par chhota bar aaye, bar j pop karo: uski right seema i hai, uski left
 * seema stack ka naya top hai -> chaudaai = i - top - 1.
 * Stack khaali karne ke liye aakhir mein height-0 ka bar jodo. O(n).
 */

#include <stdio.h>
#include <assert.h>

long long largest_rectangle(const int *h, int n)
{
    int st[2000], top = 0;
    long long best = 0;
    for (int i = 0; i <= n; i++) {
        int cur = (i == n) ? 0 : h[i];                    /* sentinel bar */
        while (top && h[st[top - 1]] >= cur) {
            int j = st[--top];
            int left = top ? st[top - 1] : -1;           /* pichhla chhota bar */
            long long area = (long long)h[j] * (i - left - 1);
            if (area > best) best = area;
        }
        st[top++] = i;
    }
    return best;
}

int main(void)
{
    int h[] = {2, 1, 5, 6, 2, 3};
    printf("largest rectangle = %lld\n", largest_rectangle(h, 6));
    assert(largest_rectangle(h, 6) == 10);

    int r[300];
    unsigned s = 7;
    for (int t = 0; t < 200; t++) {
        int n = t % 300;
        for (int i = 0; i < n; i++) { s = s * 1103515245u + 12345u; r[i] = (int)(s >> 16) % 20; }
        long long best = 0;
        for (int i = 0; i < n; i++) {                     /* brute force: har (i, j) range */
            int mn = r[i];
            for (int j = i; j < n; j++) { if (r[j] < mn) mn = r[j]; if ((long long)mn * (j - i + 1) > best) best = (long long)mn * (j - i + 1); }
        }
        assert(largest_rectangle(r, n) == best);
    }
    return 0;
}
