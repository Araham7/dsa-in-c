/* उदाहरण 03: "अक्षर जोड़ो" एक बहुत बुरा string hash क्यों है।
 *
 *   sum("listen") == sum("silent") == sum("enlist") ...   हर anagram टकराता है,
 *   और छोटे शब्दों के लिए sums एक छोटी range (~300..1500) में गिरते हैं, इसलिए ज़्यादातर buckets ख़ाली रहते हैं।
 * हम बने हुए 5-अक्षर शब्दों की list को 1024 buckets में hash करते हैं और गिनते हैं
 * कितने buckets इस्तेमाल हुए और सबसे लंबी chain।
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>

uint32_t h_sum(const char *s) { uint32_t h = 0; while (*s) h += (unsigned char)*s++; return h; }
uint32_t h_djb2(const char *s) { uint32_t h = 5381; while (*s) h = h * 33 + (unsigned char)*s++; return h; }

static void report(const char *name, uint32_t (*f)(const char *))
{
    enum { M = 1024 };
    int b[M] = {0};
    char w[6] = {0};
    int n = 0;
    for (int i = 0; i < 20000; i++) {              /* 20000 deterministic 5-अक्षर "शब्द" */
        unsigned x = (unsigned)i * 2654435761u;
        for (int j = 0; j < 5; j++) { w[j] = (char)('a' + x % 26); x /= 26; }
        b[f(w) % M]++; n++;
    }
    int used = 0, longest = 0;
    for (int i = 0; i < M; i++) { if (b[i]) used++; if (b[i] > longest) longest = b[i]; }
    printf("%-5s: %4d of %d buckets used, longest chain %5d (ideal ~%d)\n", name, used, M, longest, n / M);
}

int main(void)
{
    assert(h_sum("listen") == h_sum("silent"));       /* anagrams हमेशा टकराते हैं */
    printf("sum(\"listen\")=%u sum(\"silent\")=%u   djb2: %u vs %u\n",
           h_sum("listen"), h_sum("silent"), h_djb2("listen"), h_djb2("silent"));
    report("sum", h_sum);
    report("djb2", h_djb2);
    return 0;
}
