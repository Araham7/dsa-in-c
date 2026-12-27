/* Problem 33: String ko run-length encoding se IN PLACE compress karo, count
 *             sirf tab likho jab woh > 1 ho.  Nayi length return karo.
 *   "aabcccccaaa" -> "a2bc5a3",   "abc" -> "abc",   "aaaaaaaaaaaa" -> "a12"
 * Read/write pointers: compressed roop kabhi asli se lamba nahi hota,
 * isliye 'write' kabhi 'read' se aage nahi nikalta. Kai-digit counts digit-dar-digit likhe jaate hain.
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
            while (k > 0) s[write++] = digits[--k];        /* sabse significant pehle */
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
