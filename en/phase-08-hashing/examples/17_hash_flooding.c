/* Example 17: Hash flooding - when an ATTACKER chooses the keys.
 *
 * With a fixed, known hash like h(k) = k % m and m = 1024, an attacker can send
 * keys 0, 1024, 2048, ... that ALL land in bucket 0. Every insert then scans one
 * long chain: n inserts cost O(n^2). Real servers were knocked down this way (2011).
 * Defence: a SEEDED hash - mix the key with a secret random seed chosen at start-up,
 * so the attacker cannot predict buckets. (Python, Rust, Go and Linux do this.)
 * Embedded note: a fixed hash is fine when YOU control the keys (sensor IDs, registers).
 *
 * We count key comparisons for 20000 inserts with both hashes.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

typedef struct N { uint32_t k; struct N *next; } N;

static long insert_all(const uint32_t *keys, int n, int m, uint32_t (*h)(uint32_t, uint32_t), uint32_t seed)
{
    N **b = calloc(m, sizeof(N *));
    N *pool = malloc(n * sizeof(N));
    long cmps = 0;
    for (int i = 0; i < n; i++) {
        uint32_t j = h(keys[i], seed) % (uint32_t)m;
        int dup = 0;
        for (N *p = b[j]; p; p = p->next) { cmps++; if (p->k == keys[i]) { dup = 1; break; } }   /* check for duplicate first */
        if (!dup) { pool[i].k = keys[i]; pool[i].next = b[j]; b[j] = &pool[i]; }
    }
    free(pool); free(b);
    return cmps;
}

static uint32_t h_plain(uint32_t k, uint32_t seed) { (void)seed; return k; }
static uint32_t h_seeded(uint32_t k, uint32_t seed)
{
    uint32_t x = k ^ seed;
    x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16;
    return x;
}

int main(void)
{
    enum { N = 20000, M = 1024 };
    static uint32_t evil[N], normal[N];
    for (int i = 0; i < N; i++) { evil[i] = (uint32_t)i * M; normal[i] = (uint32_t)i * 2654435761u; }
    uint32_t seed = (uint32_t)time(NULL) * 2654435761u;     /* secret, different every run */
    printf("plain  hash, normal keys: %10ld comparisons\n", insert_all(normal, N, M, h_plain, 0));
    printf("plain  hash, ATTACK keys: %10ld comparisons  (all in one bucket!)\n", insert_all(evil, N, M, h_plain, 0));
    printf("seeded hash, ATTACK keys: %10ld comparisons\n", insert_all(evil, N, M, h_seeded, seed));
    return 0;
}
