/* प्रश्न 28: हर तत्व दो बार आता है सिवाय दो तत्वों a और b के।
 *             दोनों को O(n) समय, O(1) स्थान में खोजें।  [1,2,1,3,2,5] -> 3, 5
 * 1. x = सबका XOR = a ^ b (शून्येतर क्योंकि a != b)।
 * 2. x का कोई भी सेट बिट लें, जैसे सबसे निचला: bit = x & -x। वहाँ a और b अलग हैं।
 * 3. उस बिट के अनुसार संख्याओं को दो समूहों में बाँटें; हर समूह का XOR लें।
 *    जोड़ियाँ एक ही समूह में जाती हैं और रद्द; a और b अलग समूहों में।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

void two_unique(const int *arr, int n, int *a, int *b)
{
    uint32_t x = 0;
    for (int i = 0; i < n; i++) x ^= (uint32_t)arr[i];
    uint32_t bit = x & (~x + 1);                /* सबसे निचला सेट बिट (unsigned -x) */
    uint32_t g1 = 0, g2 = 0;
    for (int i = 0; i < n; i++) {
        if ((uint32_t)arr[i] & bit) g1 ^= (uint32_t)arr[i];
        else                        g2 ^= (uint32_t)arr[i];
    }
    *a = (int)(g1 < g2 ? g1 : g2);              /* परीक्षण के लिए निश्चित क्रम में लौटाएँ */
    *b = (int)(g1 < g2 ? g2 : g1);
}

int main(void)
{
    int arr[] = {1, 2, 1, 3, 2, 5}, a, b;
    two_unique(arr, 6, &a, &b);
    assert(a == 3 && b == 5);
    int arr2[] = {0, 7, 9, 9};
    two_unique(arr2, 4, &a, &b);
    assert(a == 0 && b == 7);
    printf("p28 OK\n");
    return 0;
}
