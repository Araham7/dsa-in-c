/* সমস্যা 37: IP address পুনর্গঠন। অঙ্ক-স্ট্রিংয়ে 3টি বিন্দু বসিয়ে
 *             বৈধ IPv4 address বানাও (4টি অংশ, প্রতিটি 0..255, সামনে শূন্য নয়
 *             শুধু "0" নিজে ছাড়া)।
 *   "25525511135" -> 255.255.11.135, 255.255.111.35
 *   "0000"        -> 0.0.0.0
 * বিকল্প: পরের অংশে দৈর্ঘ্য 1, 2 বা 3। Prune করো যখন বাকি
 * অক্ষর বাকি অংশ ভরতে পারে না (প্রতি অংশে 1..3 অক্ষর লাগে)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static char res[64][20];
static int cnt;

static int valid_part(const char *p, int len)
{
    if (len > 1 && p[0] == '0') return 0;            /* সামনে শূন্য */
    int v = 0;
    for (int i = 0; i < len; i++) v = v * 10 + (p[i] - '0');
    return v <= 255;
}

void go(const char *s, int pos, int part, char *cur, int clen)
{
    int left = (int)strlen(s) - pos;
    if (part == 4) {
        if (left == 0) { cur[clen - 1] = '\0'; strcpy(res[cnt++], cur); }
        return;
    }
    if (left < 4 - part || left > 3 * (4 - part)) return;   /* prune */
    for (int len = 1; len <= 3 && len <= left; len++) {
        if (!valid_part(s + pos, len)) continue;
        memcpy(cur + clen, s + pos, len);
        cur[clen + len] = '.';
        go(s, pos + len, part + 1, cur, clen + len + 1);
    }
}

int run(const char *s) { char cur[32]; cnt = 0; go(s, 0, 0, cur, 0); return cnt; }

int main(void)
{
    assert(run("25525511135") == 2 && strcmp(res[0], "255.255.11.135") == 0);
    assert(run("0000") == 1 && strcmp(res[0], "0.0.0.0") == 0);
    assert(run("101023") == 5);
    assert(run("1111111111111") == 0);
    printf("p37 OK\n");
    return 0;
}
