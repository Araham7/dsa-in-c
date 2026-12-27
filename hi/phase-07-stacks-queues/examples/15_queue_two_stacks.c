/*
 * 15_queue_two_stacks.c
 * ---------------------
 * विषय : दो STACKS से बनी QUEUE (एक प्रसिद्ध interview प्रश्न)।
 *
 *   in_stack : हर enqueue लेता है
 *   out_stack: dequeues सँभालता है। जब ख़ाली हो, in_stack का सब उसमें डालें -
 *              इससे क्रम उलट जाता है, तो सबसे पुरानी वस्तु ऊपर आ जाती है।
 *
 *   enqueue 1 2 3:  in=[1 2 3]  out=[]
 *   dequeue      :  pour -> in=[] out=[3 2 1] -> pop 1
 *   dequeue      :  pop 2 (डालने की ज़रूरत नहीं)
 * हर वस्तु in से out में अधिकतम एक बार जाती है -> हर ऑपरेशन AMORTISED O(1),
 * भले ही एक dequeue O(n) ले सकता है। सिद्ध करने के लिए हम moves गिनते हैं।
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
        while (in_top) { out_s[out_top++] = in_s[--in_top]; moves++; }   /* डालें */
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
