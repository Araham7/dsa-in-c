/*
 * 12_combinations.c
 * -----------------
 * বিষয় : 1..n থেকে k-টি সংখ্যা বাছো (ক্রম গুরুত্বহীন): C(n, k) উপায়।
 *
 * {1,2} আর {2,1} দুটোই বানানো এড়াতে সংখ্যা শুধু ঊর্ধ্বক্রমে বাছো:
 * x বাছার পর পরের বাছাই x + 1 থেকে শুরু।
 *
 * PRUNING: বাকি জায়গা ভরার মতো যথেষ্ট সংখ্যা না থাকলে
 * সেই শাখা explore বন্ধ করো:   need = k - size,  available = n - start + 1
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
    for (int x = start; x <= n - (k - size) + 1; x++) {   /* prune করা ঊর্ধ্বসীমা */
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
