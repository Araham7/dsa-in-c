/* সমস্যা 06: n >= 0-কে recursively ভিত্তি b (2..16)-এ স্ট্রিংয়ে রূপান্তর করো।
 *   to_base(n): n >= b হলে আগে to_base(n / b) লেখো; তারপর অঙ্ক n % b লেখো
 *   উঁচু অঙ্ক আগে তৈরি হয় কারণ recursive call আগে আসে।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

void to_base(unsigned long long n, int b, char *out, int *k)
{
    if (n >= (unsigned)b) to_base(n / b, b, out, k);
    out[(*k)++] = "0123456789ABCDEF"[n % b];
}

int main(void)
{
    char buf[70];
    int k;
    k = 0; to_base(13, 2, buf, &k);   buf[k] = 0; assert(strcmp(buf, "1101") == 0);
    k = 0; to_base(255, 16, buf, &k); buf[k] = 0; assert(strcmp(buf, "FF") == 0);
    k = 0; to_base(0, 7, buf, &k);    buf[k] = 0; assert(strcmp(buf, "0") == 0);
    char ref[70];
    for (unsigned long long n = 0; n < 200000; n += 97) {
        k = 0; to_base(n, 8, buf, &k); buf[k] = 0;
        snprintf(ref, sizeof ref, "%llo", n);
        assert(strcmp(buf, ref) == 0);
        k = 0; to_base(n, 16, buf, &k); buf[k] = 0;
        snprintf(ref, sizeof ref, "%llX", n);
        assert(strcmp(buf, ref) == 0);
    }
    printf("p06 OK\n");
    return 0;
}
