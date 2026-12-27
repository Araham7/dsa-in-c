/* সমস্যা 33: স্ট্রিং run-length encoding দিয়ে IN PLACE সংকুচিত করো, গণনা
 *             শুধু > 1 হলে লেখো।  নতুন দৈর্ঘ্য ফেরত দাও।
 *   "aabcccccaaa" -> "a2bc5a3",   "abc" -> "abc",   "aaaaaaaaaaaa" -> "a12"
 * Read/write pointers: সংকুচিত রূপ কখনো মূলের চেয়ে লম্বা নয়,
 * তাই 'write' কখনো 'read'-কে ছাড়ায় না। বহু-অঙ্কের গণনা অঙ্ক ধরে লেখা হয়।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int compress(char *s)
{
    int write = 0, read = 0;
    while (s[read]) {
        char c = s[read];
        int run = 0;
        while (s[read] == c) { read++; run++; }
        s[write++] = c;
        if (run > 1) {
            char digits[12];
            int k = 0;
            while (run > 0) { digits[k++] = (char)('0' + run % 10); run /= 10; }
            while (k > 0) s[write++] = digits[--k];        /* সবচেয়ে গুরুত্বপূর্ণ অঙ্ক আগে */
        }
    }
    s[write] = '\0';
    return write;
}

int main(void)
{
    char a[] = "aabcccccaaa", b[] = "abc", c[] = "aaaaaaaaaaaa", d[] = "";
    compress(a); assert(strcmp(a, "a2bc5a3") == 0);
    compress(b); assert(strcmp(b, "abc") == 0);
    compress(c); assert(strcmp(c, "a12") == 0);
    assert(compress(d) == 0);
    printf("p33 OK\n");
    return 0;
}
