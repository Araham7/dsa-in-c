/*
 * 15_queue_two_stacks.c
 * ---------------------
 * বিষয় : দুটি STACK দিয়ে তৈরি QUEUE (একটি চিরাচরিত interview প্রশ্ন)।
 *
 *   in_stack : প্রতিটি enqueue নেয়
 *   out_stack: dequeue সামলায়। খালি হলে in_stack-এর সব এতে ঢালো -
 *              এতে ক্রম উল্টে যায়, তাই সবচেয়ে পুরোনো বস্তু ওপরে আসে।
 *
 *   enqueue 1 2 3:  in=[1 2 3]  out=[]
 *   dequeue      :  pour -> in=[] out=[3 2 1] -> pop 1
 *   dequeue      :  pop 2 (ঢালার দরকার নেই)
 * প্রতিটি বস্তু in থেকে out-এ সর্বোচ্চ একবার যায় -> প্রতি অপারেশন AMORTISED O(1),
 * যদিও একটি dequeue O(n) নিতে পারে। প্রমাণে আমরা move গুনি।
 */

#include <stdio.h>
#include <assert.h>

#define CAP 100000
static int in_s[CAP], in_top, out_s[CAP], out_top;
static long long moves;

void enqueue(int x) { in_s[in_top++] = x; }

int dequeue(int *x)
{
    if (out_top == 0)
        while (in_top) { out_s[out_top++] = in_s[--in_top]; moves++; }   /* ঢালো */
    if (out_top == 0) return 0;
    *x = out_s[--out_top];
    return 1;
}

int main(void)
{
    int x, expect = 0, total = 0;
    unsigned r = 3;
    for (int t = 0; t < 200000; t++) {
        r = r * 1664525u + 1013904223u;
        if ((r >> 30) != 0 && total < CAP - 1) { enqueue(total++); }
        else if (dequeue(&x)) { assert(x == expect++); }
    }
    while (dequeue(&x)) assert(x == expect++);
    assert(expect == total);
    printf("%d items, %lld moves between stacks (<= one move per item: amortised O(1))\n", total, moves);
    assert(moves <= total);
    return 0;
}
