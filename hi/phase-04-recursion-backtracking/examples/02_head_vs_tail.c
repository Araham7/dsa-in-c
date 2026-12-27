/*
 * 02_head_vs_tail.c
 * -----------------
 * विषय : Recursive call के सापेक्ष काम कहाँ रखते हैं, इससे क्रम बदलता है।
 *
 *   print_down(n): पहले n प्रिंट, फिर recurse      -> n, n-1, ..., 1   ("tail" स्थिति)
 *   print_up(n)  : पहले recurse, फिर n प्रिंट      -> 1, 2, ..., n     ("head" स्थिति)
 *
 * print_up में, हर call stack पर तब तक इंतज़ार करती है जब तक गहरी calls ख़त्म न हों,
 * फिर वापस ऊपर आते हुए प्रिंट करती है। यह "वापस आते हुए काम" ही
 * recursion से चीज़ें उलटने के पीछे का मुख्य विचार है।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

void print_down(int n)
{
    if (n == 0) return;          /* base case */
    printf("%d ", n);            /* call से पहले काम */
    print_down(n - 1);
}

void print_up(int n)
{
    if (n == 0) return;
    print_up(n - 1);
    printf("%d ", n);            /* call के बाद काम (वापस आते हुए) */
}

/* बिना किसी लूप या index variable के स्ट्रिंग उल्टा प्रिंट करें */
void print_reverse(const char *s)
{
    if (*s == '\0') return;
    print_reverse(s + 1);        /* पहले बाकी उल्टा प्रिंट करें ... */
    putchar(*s);                 /* ... फिर यह अक्षर */
}

/* प्रिंट करने की बजाय buffer में बनाएँ, ताकि परीक्षण कर सकें */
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
