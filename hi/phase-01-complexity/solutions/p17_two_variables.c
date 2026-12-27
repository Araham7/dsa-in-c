/* प्रश्न 17: n पंक्तियों और m कॉलम वाली मैट्रिक्स।
 *   for (i = 0; i < n; i++)
 *       for (j = 0; j < m; j++)
 *           total += grid[i][j];
 * उत्तर: O(n * m)। O(n^2) न लिखें: n और m स्वतंत्र आकार हैं।
 * अगर n = 10 और m = 10^6 तो काम 10^7 है, n^2 = 100 या m^2 = 10^12 के आसपास भी नहीं।
 */
#include <stdio.h>
#include <assert.h>

long long count(int n, int m)
{
    long long c = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) c++;
    return c;
}

int main(void)
{
    assert(count(10, 1000000) == 10000000LL);
    assert(count(300, 7) == 2100);
    printf("p17 OK\n");
    return 0;
}
