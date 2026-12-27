/* উদাহরণ 03: "অক্ষর যোগ করো" কেন একটি ভয়ানক খারাপ string hash।
 *
 *   sum("listen") == sum("silent") == sum("enlist") ...   প্রতিটি anagram সংঘর্ষ করে,
 *   আর ছোট শব্দে sum একটি ছোট পরিসরে (~300..1500) পড়ে, তাই বেশিরভাগ bucket খালি থাকে।
 * আমরা তৈরি 5-অক্ষরের শব্দের list 1024টি bucket-এ hash করি আর গুনি
 * কতগুলো bucket ব্যবহৃত আর দীর্ঘতম chain।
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
    for (int i = 0; i < 20000; i++) {              /* 20000টি deterministic 5-অক্ষরের "শব্দ" */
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
    assert(h_sum("listen") == h_sum("silent"));       /* anagram সবসময় সংঘর্ষ করে */
    printf("sum(\"listen\")=%u sum(\"silent\")=%u   djb2: %u vs %u\n",
           h_sum("listen"), h_sum("silent"), h_djb2("listen"), h_djb2("silent"));
    report("sum", h_sum);
    report("djb2", h_djb2);
    return 0;
}
