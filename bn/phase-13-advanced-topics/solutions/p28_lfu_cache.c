/* সমস্যা 28: Capacity C-র LFU cache:
 *   get(key)        -> value বা -1; একবার ব্যবহার ধরা হয়
 *   put(key, value) -> insert/update (একবার ব্যবহার); ভরা থাকলে LEAST FREQUENTLY used
 *                      key সরাও, সমতা LEAST RECENTLY used দিয়ে ভাঙে
 * প্রতিটি operation O(1): প্রতিটি FREQUENCY-র জন্য একটি doubly linked list (নতুনটি সামনে)
 * সাথে min_freq। একবার ব্যবহার key-কে list f থেকে list f+1-এ সরায়।
 * (এখানে key ছোট integer, তাই সাধারণ অ্যারে hash map-এর কাজ করে।)
 * প্রতিটি key (freq, last-used time)-এর জন্য scan করা brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define K 64                                           /* key পরিসর */
#define MAXF 200005
static int val[K], freq[K], present[K], prv[K], nxt[K];
static int head[MAXF], tail[MAXF], size, cap, min_freq;

static void unlink_(int k) { int f = freq[k]; if (prv[k] >= 0) nxt[prv[k]] = nxt[k]; else head[f] = nxt[k]; if (nxt[k] >= 0) prv[nxt[k]] = prv[k]; else tail[f] = prv[k]; }
static void push_front(int k) { int f = freq[k]; prv[k] = -1; nxt[k] = head[f]; if (head[f] >= 0) prv[head[f]] = k; else tail[f] = k; head[f] = k; }
static void touch(int k) { unlink_(k); if (head[freq[k]] < 0 && min_freq == freq[k]) min_freq++; freq[k]++; push_front(k); }

void lfu_init(int c) { cap = c; size = 0; min_freq = 0; memset(present, 0, sizeof present); memset(head, -1, sizeof head); memset(tail, -1, sizeof tail); }
int lfu_get(int k) { if (!present[k]) return -1; touch(k); return val[k]; }
void lfu_put(int k, int v)
{
    if (cap == 0) return;
    if (present[k]) { val[k] = v; touch(k); return; }
    if (size == cap) { int e = tail[min_freq]; unlink_(e); present[e] = 0; size--; }   /* LFU, তাদের মধ্যে সবচেয়ে পুরোনো */
    present[k] = 1; val[k] = v; freq[k] = 1; push_front(k); min_freq = 1; size++;
}

int main(void)
{
    int bv[K], bf[K], bt[K], bp[K];
    for (int it = 0; it < 300; it++) {
        int c = rnd(0, 10), clock = 0;
        lfu_init(c);
        memset(bp, 0, sizeof bp);
        for (int op = 0; op < 600; op++) {
            int k = rnd(0, 15);
            clock++;
            if (rnd(0, 1)) {
                int want = bp[k] ? bv[k] : -1;
                if (bp[k]) { bf[k]++; bt[k] = clock; }
                assert(lfu_get(k) == want);
            } else {
                int v = rnd(0, 1000);
                lfu_put(k, v);
                if (c == 0) continue;
                if (bp[k]) { bv[k] = v; bf[k]++; bt[k] = clock; continue; }
                int cnt = 0, e = -1;
                for (int j = 0; j < K; j++) if (bp[j]) { cnt++; if (e < 0 || bf[j] < bf[e] || (bf[j] == bf[e] && bt[j] < bt[e])) e = j; }
                if (cnt == c) bp[e] = 0;
                bp[k] = 1; bv[k] = v; bf[k] = 1; bt[k] = clock;
            }
        }
    }
    printf("p28 OK\n");
    return 0;
}
