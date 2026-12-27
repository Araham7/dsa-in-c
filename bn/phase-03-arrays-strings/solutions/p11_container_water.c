/* সমস্যা 11: সবচেয়ে বেশি জল ধরা container। x = i-তে উচ্চতা h[i]-এর রেখা।
 *   দুটি রেখা বাছো; জল = min(h[l], h[r]) * (r - l)। সর্বোচ্চ করো।
 *   [1,8,6,2,5,4,8,3,7] -> 49 (1 আর 8-এ রেখা: min(8,7) * 7)
 * প্রান্ত থেকে two pointers। সবসময় ছোট রেখাকে ভেতরে সরাও:
 *   ছোট রেখাকে এক পাশ রেখে ক্ষেত্রফল রাখলে শুধু খারাপ হতে পারে
 *   (প্রস্থ কমে আর উচ্চতা সেই ছোট রেখায় সীমিত), তাই বাদ দাও।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long max_area(const int *h, int n)
{
    int l = 0, r = n - 1;
    long long best = 0;
    while (l < r) {
        int hh = h[l] < h[r] ? h[l] : h[r];
        long long area = (long long)hh * (r - l);
        if (area > best) best = area;
        if (h[l] < h[r]) l++; else r--;
    }
    return best;
}

int main(void)
{
    int h[] = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    assert(max_area(h, 9) == 49);
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(2, 300);
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 1000);
        long long b = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            long long a = (long long)(r[i] < r[j] ? r[i] : r[j]) * (j - i);
            if (a > b) b = a;
        }
        assert(max_area(r, n) == b);
    }
    printf("p11 OK\n");
    return 0;
}
