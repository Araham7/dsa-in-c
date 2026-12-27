/* সমস্যা 28: N-Queens।
 *   (a) N = 4-এর সব বোর্ড প্রিন্ট করো (2টি)
 *   (b) BITMASK দিয়ে N = 1..12-এর সমাধান গোনো:
 *       cols, d1, d2 হলো বর্তমান সারিতে আক্রান্ত কলামের bitmask।
 *       free = ~(cols | d1 | d2) & full
 *       সবচেয়ে নিচের free বিট p = free & -free নাও, তারপর recurse করো
 *         cols | p,  (d1 | p) << 1,  (d2 | p) >> 1
 *       (কর্ণ প্রতি সারিতে এক কলাম সরে)
 * জানা গণনা: 1 0 0 2 10 4 40 92 352 724 2680 14200
 */
#include <stdio.h>
#include <assert.h>

static int N, pos[16];
static int printed;

int safe(int r, int c)
{
    for (int i = 0; i < r; i++)
        if (pos[i] == c || pos[i] - c == i - r || pos[i] - c == r - i) return 0;
    return 1;
}

void boards(int r)
{
    if (r == N) {
        printed++;
        for (int i = 0; i < N; i++) { for (int j = 0; j < N; j++) printf(pos[i] == j ? "Q " : ". "); printf("\n"); }
        printf("\n");
        return;
    }
    for (int c = 0; c < N; c++) if (safe(r, c)) { pos[r] = c; boards(r + 1); }
}

long long count_bits(int full, unsigned cols, unsigned d1, unsigned d2)
{
    if (cols == (unsigned)full) return 1;               /* প্রতিটি কলাম ব্যবহৃত: N রানি বসানো */
    long long total = 0;
    unsigned free_ = ~(cols | d1 | d2) & full;
    while (free_) {
        unsigned p = free_ & (~free_ + 1);             /* সবচেয়ে নিচের free কলাম */
        free_ ^= p;
        total += count_bits(full, cols | p, ((d1 | p) << 1) & full, (d2 | p) >> 1);
    }
    return total;
}

int main(void)
{
    N = 4;
    boards(0);
    assert(printed == 2);
    long long expect[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200};
    for (int n = 1; n <= 12; n++) {
        long long c = count_bits((1 << n) - 1, 0, 0, 0);
        assert(c == expect[n]);
    }
    printf("counts 1..12 verified\np28 OK\n");
    return 0;
}
