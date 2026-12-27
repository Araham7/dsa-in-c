/* সমস্যা 04: N (= 10^6)-এর নিচে সব Armstrong সংখ্যা প্রিন্ট করো।
 *   n Armstrong যদি প্রতিটি অঙ্ককে অঙ্ক-সংখ্যার ঘাতে তুলে যোগ করলে n পাওয়া যায়।
 *   153 = 1^3 + 5^3 + 3^3,   1634 = 1^4 + 6^4 + 3^4 + 4^4
 * অপ্টিমাইজেশন: pow_table[d][k] = d^k আগে থেকে বের করো যাতে ভেতরের লুপে pow() না থাকে।
 */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    long long pw[10][8];
    for (int d = 0; d < 10; d++) {
        pw[d][0] = 1;
        for (int k = 1; k < 8; k++) pw[d][k] = pw[d][k - 1] * d;
    }

    int found[32], cnt = 0;
    for (int n = 1; n < 1000000; n++) {
        int k = 0;
        for (int t = n; t > 0; t /= 10) k++;            /* অঙ্কের সংখ্যা */
        long long s = 0;
        for (int t = n; t > 0; t /= 10) s += pw[t % 10][k];
        if (s == n) found[cnt++] = n;
    }
    for (int i = 0; i < cnt; i++) printf("%d ", found[i]);
    printf("\n");
    int expect[] = {1,2,3,4,5,6,7,8,9,153,370,371,407,1634,8208,9474,54748,92727,93084,548834};
    assert(cnt == 20);
    for (int i = 0; i < cnt; i++) assert(found[i] == expect[i]);
    printf("p04 OK\n");
    return 0;
}
