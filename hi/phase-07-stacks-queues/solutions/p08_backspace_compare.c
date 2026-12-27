/* प्रश्न 08: Editors में टाइप की दो स्ट्रिंग जहाँ '#' का मतलब backspace है। क्या
 *             अंतिम texts बराबर हैं?   "ab#c" vs "ad#c" -> हाँ ("ac"),  "a#c" vs "b" -> नहीं
 * (a) stack: दोनों अंतिम स्ट्रिंग बनाएँ
 * (b) O(1) space: दोनों स्ट्रिंग को अंत से चलें, उन अक्षरों को छोड़ते हुए जिन्हें
 *     बाद का '#' मिटाता है, और एक बार में एक दिखने वाला अक्षर compare करें।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static void build(const char *s, char *out)
{
    int top = 0;
    for (; *s; s++) { if (*s == '#') { if (top) top--; } else out[top++] = *s; }
    out[top] = '\0';
}
int equal_stack(const char *a, const char *b) { char x[128], y[128]; build(a, x); build(b, y); return strcmp(x, y) == 0; }

static int prev_visible(const char *s, int i)          /* i पर या उससे पहले अगले दिखने वाले char का index, या -1 */
{
    int skip = 0;
    for (; i >= 0; i--) {
        if (s[i] == '#') skip++;
        else if (skip) skip--;
        else return i;
    }
    return -1;
}

int equal_o1(const char *a, const char *b)
{
    int i = (int)strlen(a) - 1, j = (int)strlen(b) - 1;
    for (;;) {
        i = prev_visible(a, i);
        j = prev_visible(b, j);
        if (i < 0 || j < 0) return i < 0 && j < 0;
        if (a[i] != b[j]) return 0;
        i--; j--;
    }
}

int main(void)
{
    assert(equal_o1("ab#c", "ad#c") && !equal_o1("a#c", "b") && equal_o1("ab##", "c#d#"));
    char a[41], b[41];
    for (int t = 0; t < 20000; t++) {
        int n = rnd(0, 20), m = rnd(0, 20);
        for (int i = 0; i < n; i++) a[i] = "ab#"[rnd(0, 2)];
        for (int i = 0; i < m; i++) b[i] = "ab#"[rnd(0, 2)];
        a[n] = b[m] = '\0';
        assert(equal_o1(a, b) == equal_stack(a, b));
    }
    printf("p08 OK\n");
    return 0;
}
