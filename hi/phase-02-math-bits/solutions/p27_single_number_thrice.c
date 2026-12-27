/* प्रश्न 27: हर तत्व तीन बार आता है एक को छोड़कर (जो एक बार आता है)।
 *             [2,2,3,2] -> 3।  O(n) समय, O(1) स्थान।
 * XOR अब रद्द नहीं करता। हर बिट स्थान के लिए गिनें कितनी संख्याओं में वह
 * सेट है। 3 बार आने वाली संख्याएँ 3 के गुणज देती हैं, इसलिए
 *     उत्तर का बिट = (count % 3)।
 * (32 * n ऑपरेशन। एक कठिन "ones/twos" state machine इसे एक पास में करती है।)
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
    return (int)ans;                       /* बिटों को दोबारा व्याख्या करने से ऋणात्मक सँभल जाते हैं */
}

/* एक-पास संस्करण: 'ones' में वे बिट जो 1 (mod 3) बार दिखे, 'twos' में जो 2 बार */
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
