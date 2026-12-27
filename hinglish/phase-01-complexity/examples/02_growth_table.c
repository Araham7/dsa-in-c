/*
 * 02_growth_table.c
 * -----------------
 * Topic : Aam functions kitni tezi se badhte hain. Isi table ki wajah se hum
 *         Big-O ki parwah karte hain: bade n ke liye growth rate sab par haavi hota hai.
 *
 * -lm (math library) ke saath compile karo kyunki hum log2() aur pow() use karte hain.
 */

#include <stdio.h>
#include <math.h>

int main(void)
{
    int sizes[] = {1, 10, 100, 1000, 10000, 100000, 1000000};
    int count = sizeof sizes / sizeof sizes[0];

    printf("%9s %8s %9s %12s %14s %16s %10s\n",
           "n", "log2 n", "sqrt n", "n log2 n", "n^2", "n^3", "2^n");
    for (int k = 0; k < count; k++) {
        double n = sizes[k];
        double two_n = pow(2.0, n);              /* bade n ke liye inf tak overflow hota hai */
        printf("%9.0f %8.1f %9.1f %12.0f %14.0f %16.3g ",
               n, log2(n), sqrt(n), n * log2(n), n * n, n * n * n);
        if (isinf(two_n)) printf("%10s\n", "huge");
        else              printf("%10.3g\n", two_n);
    }

    /* 10^9 simple operations/second par kitna samay lagega? */
    printf("\nAt ~1e9 operations per second, for n = 1e6:\n");
    double n = 1e6;
    printf("  O(log n)   : %.2e s\n", log2(n) / 1e9);
    printf("  O(n)       : %.2e s\n", n / 1e9);
    printf("  O(n log n) : %.2e s\n", n * log2(n) / 1e9);
    printf("  O(n^2)     : %.2e s  (~17 minutes)\n", n * n / 1e9);
    printf("  O(n^3)     : %.2e s  (~31 years)\n", n * n * n / 1e9);
    printf("\nAnd O(2^n) is hopeless already at n = 60: %.2e s (~36 years)\n",
           pow(2, 60) / 1e9);
    return 0;
}
