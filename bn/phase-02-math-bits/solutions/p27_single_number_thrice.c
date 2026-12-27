/* সমস্যা 27: প্রতিটি উপাদান তিনবার আসে একটি বাদে (যেটি একবার আসে)।
 *             [2,2,3,2] -> 3।  O(n) সময়, O(1) জায়গা।
 * XOR আর কাটাকাটি করে না। প্রতিটি বিট অবস্থানে গোনো কতগুলো সংখ্যায় সেটি
 * সেট। 3 বার আসা সংখ্যা 3-এর গুণিতক দেয়, তাই
 *     উত্তরের বিট = (count % 3)।
 * (32 * n অপারেশন। একটি কঠিন "ones/twos" state machine এক পাসে করে।)
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int single_thrice(const int *a, int n)
{
    uint32_t ans = 0;
    for (int b = 0; b < 32; b++) {
        int cnt = 0;
        for (int i = 0; i < n; i++) cnt += ((uint32_t)a[i] >> b) & 1;
        if (cnt % 3) ans |= 1u << b;
    }
    return (int)ans;                       /* বিটকে পুনর্ব্যাখ্যা করলে ঋণাত্মক সামলানো যায় */
}

/* এক-পাস সংস্করণ: 'ones'-এ সেই বিট যা 1 (mod 3) বার দেখা গেছে, 'twos'-এ যা 2 বার */
int single_thrice_fsm(const int *a, int n)
{
    uint32_t ones = 0, twos = 0;
    for (int i = 0; i < n; i++) {
        uint32_t x = (uint32_t)a[i];
        ones = (ones ^ x) & ~twos;
        twos = (twos ^ x) & ~ones;
    }
    return (int)ones;
}

int main(void)
{
    int a[] = {2, 2, 3, 2};
    int b[] = {0, 1, 0, 1, 0, 1, 99};
    int c[] = {-2, -2, 1, 1, -3, 1, -3, -3, -4, -2};
    assert(single_thrice(a, 4) == 3 && single_thrice_fsm(a, 4) == 3);
    assert(single_thrice(b, 7) == 99 && single_thrice_fsm(b, 7) == 99);
    assert(single_thrice(c, 10) == -4 && single_thrice_fsm(c, 10) == -4);
    printf("p27 OK\n");
    return 0;
}
