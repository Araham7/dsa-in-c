/* সমস্যা 31: (a) দুটি int-এর Hamming দূরত্ব = popcount(a ^ b)।
 *             (b) অ্যারের সব জোড়ায় Hamming দূরত্বের যোগফল, O(32 n):
 *                 প্রতিটি বিটে, যদি k-টি সংখ্যায় সেট থাকে আর n-k-তে না থাকে,
 *                 তবে সেই বিট k * (n - k)-টি ভিন্ন জোড়া দেয়।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int hamming(uint32_t a, uint32_t b) { return __builtin_popcount(a ^ b); }

long long total_hamming(const uint32_t *a, int n)
{
    long long total = 0;
    for (int bit = 0; bit < 32; bit++) {
        long long k = 0;
        for (int i = 0; i < n; i++) k += (a[i] >> bit) & 1;
        total += k * (n - k);
    }
    return total;
}

int main(void)
{
    assert(hamming(1, 4) == 2);               /* 001 vs 100 */
    uint32_t a[] = {4, 14, 2};
    assert(total_hamming(a, 3) == 6);

    uint32_t b[300];
    for (int i = 0; i < 300; i++) b[i] = (uint32_t)i * 2654435761u;
    long long brute = 0;
    for (int i = 0; i < 300; i++) for (int j = i + 1; j < 300; j++) brute += hamming(b[i], b[j]);
    assert(brute == total_hamming(b, 300));
    printf("p31 OK\n");
    return 0;
}
