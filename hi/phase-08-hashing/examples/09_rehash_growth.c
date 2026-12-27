/* उदाहरण 09: Load factor, rehashing और AMORTISED O(1) insert।
 *
 * 1..N को एक chaining table में insert करें जो 1 bucket से शुरू होता है और दोगुना होता है
 * जब n > m (load factor > 1)। हर resize print करें और कुल node
 * moves गिनें। Dynamic ऐरे (Phase 1) की तरह: कुल moves < 2N, इसलिए हर insert
 * O(1) amortised है, भले ही rehash trigger करने वाला एक insert O(n) है।
 * असल ज़िंदगी: एक दुकान जो हर बार भरने पर दोगुनी बड़ी दुकान में जाती है -
 * हर shift तकलीफ़देह है, पर shifts कम से कम होते जाते हैं।
 *
 * हम अंत में lookup द्वारा देखी औसत chain लंबाई भी print करते हैं।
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

    long probes = 0;                                /* सफल-search की लागत */
    for (int k = 1; k <= N; k++) for (Node *p = b[mix((uint32_t)k) % m]; p; p = p->next) { probes++; if (p->key == k) break; }
    printf("load factor %.2f, average nodes checked per lookup %.2f\n", (double)n / m, (double)probes / N);

    for (int j = 0; j < m; j++) for (Node *p = b[j], *nx; p; p = nx) { nx = p->next; free(p); }
    free(b);
    return 0;
}
