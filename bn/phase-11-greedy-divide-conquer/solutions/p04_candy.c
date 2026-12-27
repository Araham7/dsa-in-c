/* সমস্যা 04: শিশুরা rating নিয়ে সারিতে দাঁড়িয়ে। প্রত্যেকে অন্তত 1টি candy পায়,
 *             আর প্রতিবেশীর চেয়ে বেশি rating-এর শিশু সেই প্রতিবেশীর চেয়ে বেশি candy
 *             পায়। ন্যূনতম মোট candy?
 *   [1, 0, 2] -> 5 (2, 1, 2);   [1, 2, 2] -> 4 (1, 2, 1)
 * দুটি greedy pass:
 *   বাঁ থেকে ডানে:  যদি r[i] > r[i-1], c[i] = c[i-1] + 1   (বাম প্রতিবেশী সন্তুষ্ট করে)
 *   ডান থেকে বাঁয়ে:  যদি r[i] > r[i+1], c[i] = max(c[i], c[i+1] + 1)
 * "প্রতিটি দিকে দীর্ঘতম অবরোহী run" সংজ্ঞা দিয়ে যাচাই:
 *   c[i] = 1 + max(বাঁ থেকে i-তে শেষ ঊর্ধ্বমুখী run, ডান থেকে)।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long candy(const int *r, int n, int *c)
{
    for (int i = 0; i < n; i++) c[i] = 1;
    for (int i = 1; i < n; i++) if (r[i] > r[i - 1]) c[i] = c[i - 1] + 1;
    for (int i = n - 2; i >= 0; i--) if (r[i] > r[i + 1] && c[i] < c[i + 1] + 1) c[i] = c[i + 1] + 1;
    long long s = 0;
    for (int i = 0; i < n; i++) s += c[i];
    return s;
}

int main(void)
{
    int a[] = {1, 0, 2}, b[] = {1, 2, 2}, c[200];
    assert(candy(a, 3, c) == 5 && candy(b, 3, c) == 4);
    int r[200];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 150);
        for (int i = 0; i < n; i++) r[i] = rnd(0, 8);
        long long want = 0;
        for (int i = 0; i < n; i++) {
            int left = 0, right = 0;
            for (int j = i; j > 0 && r[j] > r[j - 1]; j--) left++;
            for (int j = i; j + 1 < n && r[j] > r[j + 1]; j++) right++;
            want += 1 + (left > right ? left : right);
        }
        assert(candy(r, n, c) == want);
        for (int i = 0; i < n; i++) {                  /* আর নিয়ম মানা হয় */
            assert(c[i] >= 1);
            if (i && r[i] > r[i - 1]) assert(c[i] > c[i - 1]);
            if (i + 1 < n && r[i] > r[i + 1]) assert(c[i] > c[i + 1]);
        }
    }
    printf("p04 OK\n");
    return 0;
}
