/*
 * 16_rabin_karp.c
 * ---------------
 * বিষয় : Rabin-Karp: ROLLING HASH দিয়ে pattern matching।
 *
 * স্ট্রিংকে ভিত্তি B-তে একটি সংখ্যা ধরো, একটি বড় মৌলিক M-এর modulo:
 *   h("abc") = (a*B^2 + b*B + c) mod M
 * Window O(1)-এ এক ধাপ ডানে সরানো:
 *   বাম অক্ষর সরাও     : h - s[i]*B^(m-1)
 *   সরাও                : * B
 *   নতুন অক্ষর যোগ     : + s[i+m]
 * আগে hash তুলনা করো; মিললে তবেই অক্ষর তুলনা করো (যাতে
 * COLLISION বাদ দেওয়া যায় - একই hash-এর ভিন্ন স্ট্রিং)।
 * প্রত্যাশিত O(n + m)। অনেক collision হলে সবচেয়ে খারাপ O(n*m) (ভালো M-এ বিরল)।
 * একই দৈর্ঘ্যের অনেক pattern খোঁজা, বা substring সমস্যায় উজ্জ্বল।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

#define B 131ULL
#define M 1000000007ULL

int rabin_karp(const char *t, const char *p, int *pos)
{
    int n = (int)strlen(t), m = (int)strlen(p), count = 0;
    if (m == 0 || m > n) return 0;

    unsigned long long hp = 0, ht = 0, power = 1;      /* power = B^(m-1) mod M */
    for (int i = 0; i < m; i++) {
        hp = (hp * B + (unsigned char)p[i]) % M;
        ht = (ht * B + (unsigned char)t[i]) % M;
        if (i < m - 1) power = power * B % M;
    }
    for (int i = 0; ; i++) {
        if (hp == ht && memcmp(t + i, p, m) == 0)     /* মিথ্যা মিল এড়াতে যাচাই করো */
            pos[count++] = i;
        if (i + m >= n) break;
        /* roll: t[i] সরাও, t[i+m] যোগ করো   (+ M*... মান অঋণাত্মক রাখে) */
        ht = (ht + M - (unsigned char)t[i] * power % M) % M;
        ht = (ht * B + (unsigned char)t[i + m]) % M;
    }
    return count;
}

int main(void)
{
    int pos[64];
    int c = rabin_karp("abracadabra", "abra", pos);
    printf("\"abra\" found %d times at %d and %d\n", c, pos[0], pos[1]);
    assert(c == 2 && pos[0] == 0 && pos[1] == 7);

    c = rabin_karp("aaaaa", "aa", pos);
    assert(c == 4);
    c = rabin_karp("hello", "xyz", pos);
    assert(c == 0);
    return 0;
}
