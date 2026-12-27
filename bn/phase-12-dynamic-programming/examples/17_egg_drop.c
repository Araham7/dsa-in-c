/* উদাহরণ 17: EGG DROP - আর STATE বদলানো কীভাবে DP-কে অনেক দ্রুত করে।
 *
 * k-টি ডিম, n তলার building। সর্বোচ্চ নিরাপদ তলা খোঁজো; WORST case-এ
 * drop-এর সংখ্যা minimise করো।
 * (a) সরাসরি DP: E[k][n] = 1 + তলা x-এর ওপর max(E[k-1][x-1], E[k][n-x])-এর min
 *     (ডিম ভাঙে: একটি কম ডিম নিয়ে নিচে খোঁজো; টেকে: ওপরে খোঁজো)
 *     O(k n^2)।
 * (b) প্রশ্ন উল্টাও: f[m][k] = m-টি drop আর k-টি ডিমে সর্বোচ্চ কতগুলো তলা
 *     সামলাতে পারো।  f[m][k] = f[m-1][k-1] + 1 + f[m-1][k]
 *     (সঠিক তলা থেকে ফেলো: নিচে f[m-1][k-1] তলা যাচাই করা যায়, ওপরে f[m-1][k])
 *     উত্তর = ক্ষুদ্রতম m যেখানে f[m][k] >= n।  O(k * answer) - খুব ছোট।
 * 2টি ডিম আর 100 তলায় উত্তর 14।
 * বাস্তব জীবন: সীমিত prototype দিয়ে phone model-এর drop height test করা;
 * সীমিত test run দিয়ে প্রথম খারাপ commit খোঁজা।
 */
#include <stdio.h>
#include <assert.h>

#define MAXK 6
#define MAXN 400
static int E[MAXK + 1][MAXN + 1];

int egg_direct(int k, int n)
{
    for (int f = 0; f <= n; f++) E[1][f] = f;          /* একটি ডিম: নিচ থেকে প্রতিটি তলা চেষ্টা করো */
    for (int e = 2; e <= k; e++) {
        E[e][0] = 0;
        for (int f = 1; f <= n; f++) {
            E[e][f] = 1 << 30;
            for (int x = 1; x <= f; x++) {
                int worst = E[e - 1][x - 1] > E[e][f - x] ? E[e - 1][x - 1] : E[e][f - x];
                if (1 + worst < E[e][f]) E[e][f] = 1 + worst;
            }
        }
    }
    return E[k][n];
}

int egg_floors(int k, long long n)                     /* বিশাল n-এও চলে */
{
    long long f[MAXK + 1] = {0};                       /* বর্তমান m-এর জন্য f[e] */
    int m = 0;
    while (f[k] < n) {
        m++;
        for (int e = k; e >= 1; e--) f[e] = f[e - 1] + 1 + f[e];   /* e নিচের দিকে: f[e-1] এখনও পুরোনো মান */
    }
    return m;
}

int main(void)
{
    printf("2 eggs, 100 floors: %d drops in the worst case\n", egg_floors(2, 100));
    assert(egg_floors(2, 100) == 14 && egg_direct(2, 100) == 14);
    for (int k = 1; k <= MAXK; k++) for (int n = 0; n <= MAXN; n += 7) assert(egg_direct(k, n) == egg_floors(k, n));
    printf("3 eggs, 10^9 floors: %d drops\n", egg_floors(3, 1000000000LL));
    printf("egg drop OK\n");
    return 0;
}
