/* সমস্যা 01: শুধু recursion দিয়ে (লুপ নয়), বানাও
 *   (a) 1 2 ... n      (b) n ... 2 1      (c) 1 2 ... n ... 2 1  (একটি "পাহাড়")
 * ফল একটি buffer-এ লেখা হয় যাতে পরীক্ষা করা যায়।
 * (c) call-এর আগে এবং পরে কাজ: n লেখো, recurse, আবার n লেখো।
 */
#include <stdio.h>
#include <assert.h>

void up(int n, int *out, int *k)   { if (n == 0) return; up(n - 1, out, k); out[(*k)++] = n; }
void down(int n, int *out, int *k) { if (n == 0) return; out[(*k)++] = n; down(n - 1, out, k); }

/* mountain(i, n): i লেখে, তারপর ভেতরের পাহাড়, তারপর আবার i (চূড়া বাদে) */
void mountain(int i, int n, int *out, int *k)
{
    out[(*k)++] = i;
    if (i == n) return;                  /* চূড়া একবার লেখা */
    mountain(i + 1, n, out, k);
    out[(*k)++] = i;
}

int main(void)
{
    int out[64], k;
    k = 0; up(5, out, &k);   for (int i = 0; i < 5; i++) assert(out[i] == i + 1);
    k = 0; down(5, out, &k); for (int i = 0; i < 5; i++) assert(out[i] == 5 - i);
    k = 0; mountain(1, 4, out, &k);
    int e[] = {1, 2, 3, 4, 3, 2, 1};
    assert(k == 7);
    for (int i = 0; i < 7; i++) assert(out[i] == e[i]);
    printf("p01 OK\n");
    return 0;
}
