/*
 * 01_counting_operations.c
 * ------------------------
 * Topic : Algorithm ko seconds ki jagah basic operations GINKAR naapna.
 *
 * Seconds machine, compiler aur aur kya chal raha hai, us par nirbhar karte hain.
 * Basic steps ki SANKHYA sirf algorithm aur input size n par nirbhar karti hai.
 * Hum ek global counter 'ops' jodte hain aur har basic step par ise ek badhate hain.
 */

#include <stdio.h>

static long long ops = 0;   /* global step counter */

/* Array ka jod: har element par ek jod -> n steps -> O(n) */
long long sum_array(const int *a, int n)
{
    long long s = 0;
    for (int i = 0; i < n; i++) {
        s += a[i];
        ops++;              /* basic operation gino */
    }
    return s;
}

/* Pairs (i, j), i < j, gino jismein a[i] + a[j] == target.
   Andar ka loop (n-1) + (n-2) + ... + 1 = n(n-1)/2 baar chalta hai -> O(n^2) */
int count_pairs(const int *a, int n, int target)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            ops++;
            if (a[i] + a[j] == target) c++;
        }
    return c;
}

/* n kuch bhi ho, kaam constant -> O(1) */
int first_plus_last(const int *a, int n)
{
    ops++;
    return a[0] + a[n - 1];
}

int main(void)
{
    static int a[4000];
    for (int i = 0; i < 4000; i++) a[i] = i % 10;

    printf("%8s %14s %14s %14s\n", "n", "O(1) ops", "O(n) ops", "O(n^2) ops");
    for (int n = 500; n <= 4000; n *= 2) {
        long long o1, on, on2;
        ops = 0; first_plus_last(a, n); o1 = ops;
        ops = 0; sum_array(a, n);       on = ops;
        ops = 0; count_pairs(a, n, 9);  on2 = ops;
        printf("%8d %14lld %14lld %14lld\n", n, o1, on, on2);
    }
    printf("\nObserve: doubling n -> O(1) same, O(n) doubles, O(n^2) becomes 4x.\n");
    return 0;
}
