/* उदाहरण 17: EGG DROP - और STATE बदलना DP को कैसे बहुत तेज़ बनाता है।
 *
 * k अंडे, n floors वाली building। सबसे ऊँचा safe floor खोजें; WORST case में
 * drops की संख्या minimise करें।
 * (a) सीधा DP: E[k][n] = 1 + floor x पर max(E[k-1][x-1], E[k][n-x]) का min
 *     (अंडा टूटता है: एक कम अंडे के साथ नीचे खोजें; बचता है: ऊपर खोजें)
 *     O(k n^2)।
 * (b) सवाल पलटें: f[m][k] = m drops और k अंडों के साथ आप सबसे ज़्यादा कितने floors
 *     संभाल सकते हैं।  f[m][k] = f[m-1][k-1] + 1 + f[m-1][k]
 *     (सही floor से गिराएँ: नीचे आप f[m-1][k-1] floors जाँच सकते हैं, ऊपर f[m-1][k])
 *     उत्तर = सबसे छोटा m जहाँ f[m][k] >= n।  O(k * answer) - बहुत छोटा।
 * 2 अंडे और 100 floors के साथ उत्तर 14 है।
 * असल ज़िंदगी: सीमित prototypes के साथ phone model की drop height test करना;
 * सीमित test runs के साथ पहला ख़राब commit खोजना।
 */
#include <stdio.h>
#include <assert.h>

#define MAXK 6
#define MAXN 400
static int E[MAXK + 1][MAXN + 1];

int egg_direct(int k, int n)
{
    for (int f = 0; f <= n; f++) E[1][f] = f;          /* एक अंडा: नीचे से हर floor आज़माएँ */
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

int egg_floors(int k, long long n)                     /* बहुत बड़े n के लिए चलता है */
{
    long long f[MAXK + 1] = {0};                       /* current m के लिए f[e] */
    int m = 0;
    while (f[k] < n) {
        m++;
        for (int e = k; e >= 1; e--) f[e] = f[e - 1] + 1 + f[e];   /* e नीचे की ओर: f[e-1] अब भी पुराना मान */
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
