/* प्रश्न 07:
 *   for (i = 0; i < n; i++) work();
 *   for (j = 0; j < m; j++) work();
 * उत्तर: n + m iterations -> O(n + m)। (एक के बाद एक लूप जुड़ते हैं, गुणा नहीं होते।)
 */
#include <stdio.h>
#include <assert.h>

long long count(int n, int m)
{
    long long c = 0;
    for (int i = 0; i < n; i++) c++;
    for (int j = 0; j < m; j++) c++;
    return c;
}

int main(void)
{
    assert(count(100, 50) == 150);
    assert(count(1000, 1000) == 2000);     /* 2n, n^2 नहीं */
    printf("p07 OK\n");
    return 0;
}
