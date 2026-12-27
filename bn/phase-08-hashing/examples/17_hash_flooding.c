/* উদাহরণ 17: Hash flooding - যখন আক্রমণকারী key বাছে।
 *
 * h(k) = k % m আর m = 1024-এর মতো স্থির, পরিচিত hash-এ আক্রমণকারী
 * key 0, 1024, 2048, ... পাঠাতে পারে যা সব bucket 0-তে পড়ে। তখন প্রতিটি insert একটি
 * লম্বা chain scan করে: n-টি insert O(n^2) নেয়। আসল server এভাবে পড়ে গিয়েছিল (2011)।
 * প্রতিরক্ষা: SEEDED hash - key-কে start-up-এ বাছা গোপন random seed-এর সাথে মেশাও,
 * যাতে আক্রমণকারী bucket আন্দাজ করতে না পারে। (Python, Rust, Go আর Linux এটা করে।)
 * Embedded নোট: key তুমি নিয়ন্ত্রণ করলে স্থির hash ঠিক আছে (sensor ID, register)।
 *
 * দুটি hash-এ 20000টি insert-এর key তুলনা গুনি।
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
        for (N *p = b[j]; p; p = p->next) { cmps++; if (p->k == keys[i]) { dup = 1; break; } }   /* আগে duplicate যাচাই করো */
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
    uint32_t seed = (uint32_t)time(NULL) * 2654435761u;     /* গোপন, প্রতি run-এ আলাদা */
    printf("plain  hash, normal keys: %10ld comparisons\n", insert_all(normal, N, M, h_plain, 0));
    printf("plain  hash, ATTACK keys: %10ld comparisons  (all in one bucket!)\n", insert_all(evil, N, M, h_plain, 0));
    printf("seeded hash, ATTACK keys: %10ld comparisons\n", insert_all(evil, N, M, h_seeded, seed));
    return 0;
}
