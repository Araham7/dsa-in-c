/* সমস্যা 13: দৈর্ঘ্য n-এর সব বাইনারি স্ট্রিং বানাও যাতে পরপর দুটি 1 নেই।
 *   n = 3: 000 001 010 100 101   (5টি স্ট্রিং)
 * প্রতিটি অবস্থানে বিকল্প: '0' সবসময় চলে; '1' শুধু আগের অক্ষর '1' না হলে।
 * গণনা Fibonacci(n + 2): 2, 3, 5, 8, 13 ...
 */
#include <stdio.h>
#include <assert.h>

static long long count;

void gen(char *buf, int pos, int n, int print)
{
    if (pos == n) {
        buf[n] = '\0';
        if (print) printf("%s ", buf);
        count++;
        return;
    }
    buf[pos] = '0';
    gen(buf, pos + 1, n, print);
    if (pos == 0 || buf[pos - 1] != '1') {
        buf[pos] = '1';
        gen(buf, pos + 1, n, print);
    }
}

int main(void)
{
    char buf[40];
    gen(buf, 0, 3, 1);
    printf("\n");
    assert(count == 5);
    long long fa = 1, fb = 2;                      /* c(0) = 1, c(1) = 2, c(n) = c(n-1) + c(n-2) */
    for (int n = 1; n <= 30; n++) {
        long long fc = fa + fb; fa = fb; fb = fc; /* এখন fa = c(n) */
        count = 0;
        gen(buf, 0, n, 0);
        assert(count == fa);
    }
    printf("p13 OK\n");
    return 0;
}
