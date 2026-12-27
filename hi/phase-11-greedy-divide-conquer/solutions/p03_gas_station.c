/* प्रश्न 03: Gas station circuit। Station i पर gas[i] लीटर, station i+1 तक चलाने के लिए
 *             cost[i] लीटर (circular)। वह start station खोजें जहाँ से आप
 *             पूरा चक्कर एक बार चला सकें, या -1। (उत्तर मौजूद हो तो unique है।)
 * Greedy, एक pass:
 *   - अगर कुल gas < कुल cost: असंभव
 *   - 'start' से चलाएँ; अगर tank station i पर ऋणात्मक हो जाए, start और i के
 *     बीच का कोई station भी उत्तर नहीं हो सकता (हर एक i पर और भी कम
 *     fuel के साथ पहुँचता), इसलिए i+1 से दोबारा शुरू करें।
 * हर start को simulate करके जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int can_complete(const int *gas, const int *cost, int n)
{
    long long total = 0, tank = 0;
    int start = 0;
    for (int i = 0; i < n; i++) {
        total += gas[i] - cost[i];
        tank += gas[i] - cost[i];
        if (tank < 0) { start = i + 1; tank = 0; }      /* start..i सभी छोड़ें */
    }
    return total >= 0 ? start : -1;
}

int main(void)
{
    int g[] = {1, 2, 3, 4, 5}, c[] = {3, 4, 5, 1, 2};
    assert(can_complete(g, c, 5) == 3);
    int x[50], y[50];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 40);
        for (int i = 0; i < n; i++) { x[i] = rnd(0, 10); y[i] = rnd(0, 10); }
        int want = -1;
        for (int s = 0; s < n && want < 0; s++) {
            long long tank = 0; int ok = 1;
            for (int k = 0; k < n && ok; k++) { int i = (s + k) % n; tank += x[i] - y[i]; if (tank < 0) ok = 0; }
            if (ok) want = s;
        }
        assert(can_complete(x, y, n) == want);
    }
    printf("p03 OK\n");
    return 0;
}
