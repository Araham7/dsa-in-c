/*
 * 12_combinations.c
 * -----------------
 * विषय : 1..n में से k संख्याएँ चुनें (क्रम मायने नहीं): C(n, k) तरीके।
 *
 * {1,2} और {2,1} दोनों बनाने से बचने के लिए, संख्याएँ सिर्फ़ बढ़ते क्रम में चुनें:
 * x चुनने के बाद, अगला चुनाव x + 1 से शुरू होता है।
 *
 * PRUNING: अगर बची जगहें भरने के लिए पर्याप्त संख्याएँ नहीं बचीं,
 * उस शाखा को explore करना बंद करें:   need = k - size,  available = n - start + 1
 */

#include <stdio.h>
#include <assert.h>

static long long count, nodes;

void combine(int n, int k, int start, int *cur, int size, int print)
{
    nodes++;
    if (size == k) {
        if (print) { printf("{"); for (int i = 0; i < k; i++) printf(i ? ",%d" : "%d", cur[i]); printf("} "); }
        count++;
        return;
    }
    for (int x = start; x <= n - (k - size) + 1; x++) {   /* prune की गई ऊपरी सीमा */
        cur[size] = x;
        combine(n, k, x + 1, cur, size + 1, print);
    }
}

int main(void)
{
    int cur[20];
    combine(5, 3, 1, cur, 0, 1);
    printf("\nC(5,3) = %lld\n", count);
    assert(count == 10);

    count = nodes = 0;
    combine(20, 10, 1, cur, 0, 0);
    printf("C(20,10) = %lld, explored %lld nodes\n", count, nodes);
    assert(count == 184756);
    return 0;
}
