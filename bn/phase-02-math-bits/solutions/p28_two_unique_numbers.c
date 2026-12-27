/* সমস্যা 28: প্রতিটি উপাদান দুবার আসে শুধু দুটি উপাদান a আর b বাদে।
 *             দুটিকেই O(n) সময়, O(1) জায়গায় খোঁজো।  [1,2,1,3,2,5] -> 3, 5
 * 1. x = সবার XOR = a ^ b (অশূন্য কারণ a != b)।
 * 2. x-এর যেকোনো সেট বিট নাও, যেমন সবচেয়ে নিচেরটা: bit = x & -x। সেখানে a আর b আলাদা।
 * 3. সেই বিট অনুযায়ী সংখ্যাগুলো দুই দলে ভাগ করো; প্রতি দলের XOR নাও।
 *    জোড়াগুলো একই দলে গিয়ে কাটাকাটি; a আর b ভিন্ন দলে।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

void two_unique(const int *arr, int n, int *a, int *b)
{
    uint32_t x = 0;
    for (int i = 0; i < n; i++) x ^= (uint32_t)arr[i];
    uint32_t bit = x & (~x + 1);                /* সবচেয়ে নিচের সেট বিট (unsigned -x) */
    uint32_t g1 = 0, g2 = 0;
    for (int i = 0; i < n; i++) {
        if ((uint32_t)arr[i] & bit) g1 ^= (uint32_t)arr[i];
        else                        g2 ^= (uint32_t)arr[i];
    }
    *a = (int)(g1 < g2 ? g1 : g2);              /* পরীক্ষার জন্য নির্দিষ্ট ক্রমে ফেরত */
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
