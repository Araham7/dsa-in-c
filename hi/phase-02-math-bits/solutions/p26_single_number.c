/* प्रश्न 26: हर तत्व दो बार आता है एक को छोड़कर। उसे O(n) समय और
 *             O(1) स्थान में खोजें।  [4,1,2,1,2] -> 4
 * सबका XOR: जोड़ियाँ रद्द (x ^ x = 0), अकेला बचता है।
 */
#include <stdio.h>
#include <assert.h>

int single(const int *a, int n) { int x = 0; for (int i = 0; i < n; i++) x ^= a[i]; return x; }

int main(void)
{
    int a[] = {4, 1, 2, 1, 2};
    int b[] = {7};
    int c[] = {-3, 5, 5, 9, 9, 0, 0};
    assert(single(a, 5) == 4 && single(b, 1) == 7 && single(c, 7) == -3);
    printf("p26 OK\n");
    return 0;
}
