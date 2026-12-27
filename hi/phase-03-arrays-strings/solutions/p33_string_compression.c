/* प्रश्न 33: स्ट्रिंग को run-length encoding से IN PLACE संपीड़ित करें, गिनती
 *             सिर्फ़ तब लिखें जब वह > 1 हो।  नई लंबाई लौटाएँ।
 *   "aabcccccaaa" -> "a2bc5a3",   "abc" -> "abc",   "aaaaaaaaaaaa" -> "a12"
 * Read/write pointers: संपीड़ित रूप कभी मूल से लंबा नहीं होता,
 * इसलिए 'write' कभी 'read' से आगे नहीं निकलता। कई-अंकों की गिनती अंक-दर-अंक लिखी जाती है।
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
            while (k > 0) s[write++] = digits[--k];        /* सबसे महत्वपूर्ण अंक पहले */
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
