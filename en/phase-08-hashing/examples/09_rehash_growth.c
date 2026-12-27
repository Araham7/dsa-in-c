/* Example 09: Load factor, rehashing and AMORTISED O(1) insert.
 *
 * Insert 1..N into a chaining table that starts with 1 bucket and doubles
 * when n > m (load factor > 1). Print every resize and count the total node
 * moves. Like the dynamic array (Phase 1): total moves < 2N, so each insert is
 * O(1) amortised, even though a single insert that triggers a rehash is O(n).
 * Real life: a shop that moves to a shop TWICE as big every time it is full -
 * each move is painful, but moves become rarer and rarer.
 *
 * We also print the average chain length seen by a lookup at the end.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

typedef struct Node { int key; struct Node *next; } Node;

static uint32_t mix(uint32_t x) { x ^= x >> 16; x *= 0x45d9f3bu; x ^= x >> 16; return x; }

int main(void)
{
    int m = 1, n = 0;
    long moves = 0;
    Node **b = calloc(m, sizeof(Node *));
    const int N = 100000;
    for (int k = 1; k <= N; k++) {
        Node *nd = malloc(sizeof *nd);
        uint32_t i = mix((uint32_t)k) % m;
        nd->key = k; nd->next = b[i]; b[i] = nd; n++;
        if (n > m) {
            int m2 = m * 2;
            Node **nb = calloc(m2, sizeof(Node *));
            for (int j = 0; j < m; j++)
                for (Node *p = b[j], *nx; p; p = nx) { nx = p->next; uint32_t t = mix((uint32_t)p->key) % m2; p->next = nb[t]; nb[t] = p; moves++; }
            free(b); b = nb;
            if (m2 >= 1024 && (m2 & (m2 - 1)) == 0 && m2 <= 131072) printf("resize %6d -> %6d buckets after %6d inserts\n", m, m2, n);
            m = m2;
        }
    }
    printf("total node moves = %ld for %d inserts (%.2f per insert)\n", moves, N, (double)moves / N);
    assert(moves < 2L * N);

    long probes = 0;                                /* successful-search cost */
    for (int k = 1; k <= N; k++) for (Node *p = b[mix((uint32_t)k) % m]; p; p = p->next) { probes++; if (p->key == k) break; }
    printf("load factor %.2f, average nodes checked per lookup %.2f\n", (double)n / m, (double)probes / N);

    for (int j = 0; j < m; j++) for (Node *p = b[j], *nx; p; p = nx) { nx = p->next; free(p); }
    free(b);
    return 0;
}
