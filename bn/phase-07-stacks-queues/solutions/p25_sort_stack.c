/* সমস্যা 25: Stack এমনভাবে sort করো যাতে ক্ষুদ্রতম ওপরে থাকে, ব্যবহার করে
 *   (a) একটি বাড়তি stack: input থেকে x pop করো; 'sorted' থেকে বড় বস্তু আবার
 *       input-এ নাও যতক্ষণ না x বসে; x push করো।  (O(n^2), O(n) বাড়তি)
 *   (b) শুধু recursion (call stack-ই বাড়তি storage):
 *       sort(s): x pop করো, sort(rest), x-কে sorted rest-এ insert করো
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int a[512]; int n; } St;
static void push(St *s, int x) { s->a[s->n++] = x; }
static int pop(St *s) { return s->a[--s->n]; }
static int top(const St *s) { return s->a[s->n - 1]; }

void sort_with_stack(St *in)
{
    St sorted = {.n = 0};                    /* ওপরে বৃহত্তম রাখবে */
    while (in->n) {
        int x = pop(in);
        while (sorted.n && top(&sorted) > x) push(in, pop(&sorted));
        push(&sorted, x);
    }
    while (sorted.n) push(in, pop(&sorted)); /* উল্টাও: ক্ষুদ্রতম ওপরে আসে */
}

static void insert_sorted(St *s, int x)      /* s-এর ওপরে ক্ষুদ্রতম */
{
    if (!s->n || x <= top(s)) { push(s, x); return; }
    int t = pop(s);
    insert_sorted(s, x);
    push(s, t);
}
void sort_recursive(St *s)
{
    if (!s->n) return;
    int x = pop(s);
    sort_recursive(s);
    insert_sorted(s, x);
}

int main(void)
{
    for (int t = 0; t < 300; t++) {
        St a = {.n = 0}, b = {.n = 0};
        int n = rnd(0, 200);
        for (int i = 0; i < n; i++) { int v = rnd(-20, 20); push(&a, v); push(&b, v); }
        sort_with_stack(&a);
        sort_recursive(&b);
        for (int i = 1; i < n; i++) { assert(a.a[i - 1] >= a.a[i]); assert(b.a[i - 1] >= b.a[i]); }   /* top = ক্ষুদ্রতম */
        for (int i = 0; i < n; i++) assert(a.a[i] == b.a[i]);
    }
    printf("p25 OK\n");
    return 0;
}
