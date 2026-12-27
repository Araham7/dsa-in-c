/* Example 06: HUFFMAN CODING - the optimal prefix-free code, built greedily.
 *
 * Frequent symbols get SHORT bit strings, rare ones get LONG ones. No code is a
 * prefix of another, so the bit stream decodes without separators.
 * Greedy: put every symbol in a min-heap by frequency; repeatedly take the two
 * LEAST frequent nodes, join them under a new node (freq = sum), push it back.
 * The last node is the root; left edge = 0, right edge = 1.
 * Real life: ZIP/gzip (DEFLATE), JPEG and MP3 all use Huffman coding as a stage.
 * Shown: build, print the code table, encode and decode a message, compare total
 * bits with a fixed 8-bit code, and check the cost against the "merge cost"
 * formula (sum of all internal node weights = total encoded bits).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/heap.h"

typedef struct { long long freq; int left, right; unsigned char sym; } HNode;   /* node pool; -1 = no child */
static HNode pool[512];
static int npool;
static char code[256][64];

static void assign(int v, char *buf, int depth)
{
    if (pool[v].left < 0) {                            /* leaf */
        buf[depth] = '\0';
        strcpy(code[pool[v].sym], depth ? buf : "0");  /* a 1-symbol message still needs 1 bit */
        return;
    }
    buf[depth] = '0'; assign(pool[v].left, buf, depth + 1);
    buf[depth] = '1'; assign(pool[v].right, buf, depth + 1);
}

int build_huffman(const long long *freq, long long *internal_sum)
{
    Heap h = {0};
    npool = 0;
    *internal_sum = 0;
    for (int c = 0; c < 256; c++) if (freq[c]) {
        pool[npool] = (HNode){freq[c], -1, -1, (unsigned char)c};
        heap_push(&h, freq[c] * 1024 + npool);        /* key = freq, then node id */
        npool++;
    }
    if (npool == 0) { heap_free(&h); return -1; }
    while (h.n > 1) {
        long long a = heap_pop(&h), b = heap_pop(&h);
        int x = (int)(a % 1024), y = (int)(b % 1024);
        pool[npool] = (HNode){pool[x].freq + pool[y].freq, x, y, 0};
        *internal_sum += pool[npool].freq;             /* every merge adds its weight once */
        heap_push(&h, pool[npool].freq * 1024 + npool);
        npool++;
    }
    int root = (int)(heap_pop(&h) % 1024);
    heap_free(&h);
    char buf[64];
    memset(code, 0, sizeof code);
    assign(root, buf, 0);
    return root;
}

int main(void)
{
    const char *msg = "abracadabra alakazam! a big bad cat";
    long long freq[256] = {0}, internal;
    for (const char *p = msg; *p; p++) freq[(unsigned char)*p]++;
    int root = build_huffman(freq, &internal);

    printf("symbol freq code\n");
    for (int c = 0; c < 256; c++) if (freq[c]) printf("  '%c'   %2lld   %s\n", c, freq[c], code[c]);

    char bits[2048] = "";
    for (const char *p = msg; *p; p++) strcat(bits, code[(unsigned char)*p]);
    size_t nbits = strlen(bits);
    printf("Huffman: %zu bits   fixed 8-bit: %zu bits   (%.0f%% of the size)\n", nbits, 8 * strlen(msg), 100.0 * nbits / (8 * strlen(msg)));
    assert((long long)nbits == internal);              /* total bits = sum of merge weights */

    char decoded[256];                                 /* decode by walking the tree */
    int k = 0, v = root;
    for (size_t i = 0; i < nbits; i++) {
        v = bits[i] == '0' ? pool[v].left : pool[v].right;
        if (pool[v].left < 0) { decoded[k++] = (char)pool[v].sym; v = root; }
    }
    decoded[k] = '\0';
    assert(strcmp(decoded, msg) == 0);
    for (int a = 0; a < 256; a++) for (int b = 0; b < 256; b++)   /* prefix-free check */
        if (a != b && freq[a] && freq[b]) assert(strncmp(code[a], code[b], strlen(code[a])) != 0);
    printf("decoded back correctly; no code is a prefix of another\n");
    return 0;
}
