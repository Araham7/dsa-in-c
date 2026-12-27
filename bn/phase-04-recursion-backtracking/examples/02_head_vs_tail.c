/*
 * 02_head_vs_tail.c
 * -----------------
 * বিষয় : Recursive call-এর সাপেক্ষে কাজ কোথায় রাখো, তাতে ক্রম বদলায়।
 *
 *   print_down(n): আগে n প্রিন্ট, তারপর recurse    -> n, n-1, ..., 1   ("tail" অবস্থান)
 *   print_up(n)  : আগে recurse, তারপর n প্রিন্ট    -> 1, 2, ..., n     ("head" অবস্থান)
 *
 * print_up-এ প্রতিটি call stack-এ অপেক্ষা করে যতক্ষণ গভীর call শেষ না হয়,
 * তারপর ফেরার পথে প্রিন্ট করে। এই "ফেরার পথের কাজ"-ই
 * recursion দিয়ে জিনিস উল্টানোর মূল ভাবনা।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

void print_down(int n)
{
    if (n == 0) return;          /* base case */
    printf("%d ", n);            /* call-এর আগে কাজ */
    print_down(n - 1);
}

void print_up(int n)
{
    if (n == 0) return;
    print_up(n - 1);
    printf("%d ", n);            /* call-এর পরে কাজ (ফেরার পথে) */
}

/* কোনো লুপ বা index variable ছাড়া স্ট্রিং উল্টো প্রিন্ট করো */
void print_reverse(const char *s)
{
    if (*s == '\0') return;
    print_reverse(s + 1);        /* আগে বাকিটা উল্টো প্রিন্ট করো ... */
    putchar(*s);                 /* ... তারপর এই অক্ষর */
}

/* প্রিন্টের বদলে buffer-এ বানাও, যাতে পরীক্ষা করা যায় */
void reverse_into(const char *s, char *out, int *k)
{
    if (*s == '\0') return;
    reverse_into(s + 1, out, k);
    out[(*k)++] = *s;
}

int main(void)
{
    printf("print_down(5): "); print_down(5); printf("\n");
    printf("print_up(5)  : "); print_up(5);   printf("\n");
    printf("reverse of \"recursion\": "); print_reverse("recursion"); printf("\n");

    char out[32];
    int k = 0;
    reverse_into("stack", out, &k);
    out[k] = '\0';
    assert(strcmp(out, "kcats") == 0);
    return 0;
}
