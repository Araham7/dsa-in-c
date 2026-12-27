/* উদাহরণ 06: HUFFMAN CODING - optimal prefix-free code, greedily তৈরি।
 *
 * ঘনঘন symbol ছোট bit string পায়, বিরলগুলো লম্বা। কোনো code
 * অন্যটির prefix নয়, তাই bit stream separator ছাড়াই decode হয়।
 * Greedy: প্রতিটি symbol frequency অনুযায়ী min-heap-এ রাখো; বারবার দুটি
 * সবচেয়ে কম আসা node নাও, নতুন node-এর (freq = যোগফল) নিচে জোড়ো, আবার push করো।
 * শেষ node হলো root; left edge = 0, right edge = 1।
 * বাস্তব জীবন: ZIP/gzip (DEFLATE), JPEG আর MP3 সবাই Huffman coding একটি ধাপ হিসেবে ব্যবহার করে।
 * দেখানো: বানানো, code table print, message encode আর decode, মোট
 * bit স্থির 8-bit code-এর সাথে তুলনা, আর খরচ "merge cost"
 * সূত্র দিয়ে যাচাই (সব internal node weight-এর যোগফল = মোট encoded bit)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/heap.h"

typedef struct { long long freq; int left, right; unsigned char sym; } HNode;   /* node pool; -1 = child নেই */
static HNode pool[512];
static int npool;
static char code[256][64];

static void assign(int v, char *buf, int depth)
{
    if (pool[v].left < 0) {                            /* leaf */
        buf[depth] = '\0';
        strcpy(code[pool[v].sym], depth ? buf : "0");  /* 1-symbol message-এও 1 bit লাগে */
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
        heap_push(&h, freq[c] * 1024 + npool);        /* key = freq, তারপর node id */
        npool++;
    }
    if (npool == 0) { heap_free(&h); return -1; }
    while (h.n > 1) {
        long long a = heap_pop(&h), b = heap_pop(&h);
        int x = (int)(a % 1024), y = (int)(b % 1024);
        pool[npool] = (HNode){pool[x].freq + pool[y].freq, x, y, 0};
        *internal_sum += pool[npool].freq;             /* প্রতিটি merge তার weight একবার যোগ করে */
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
    assert((long long)nbits == internal);              /* মোট bit = merge weight-এর যোগফল */

    char decoded[256];                                 /* tree ধরে হেঁটে decode করো */
    int k = 0, v = root;
    for (size_t i = 0; i < nbits; i++) {
        v = bits[i] == '0' ? pool[v].left : pool[v].right;
        if (pool[v].left < 0) { decoded[k++] = (char)pool[v].sym; v = root; }
    }
    decoded[k] = '\0';
    assert(strcmp(decoded, msg) == 0);
    for (int a = 0; a < 256; a++) for (int b = 0; b < 256; b++)   /* prefix-free যাচাই */
        if (a != b && freq[a] && freq[b]) assert(strncmp(code[a], code[b], strlen(code[a])) != 0);
    printf("decoded back correctly; no code is a prefix of another\n");
    return 0;
}
