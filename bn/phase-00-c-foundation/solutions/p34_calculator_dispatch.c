/* সমস্যা 34: ফাংশন পয়েন্টারের ডিসপ্যাচ টেবিলওয়ালা ক্যালকুলেটর।
 *             অপারেটর char (+ - * / %) দেওয়া হলে সঠিক ফাংশন খুঁজে
 *             ডাকো। অজানা অপারেটর বা শূন্য দিয়ে ভাগ -> ত্রুটি।
 */
#include <stdio.h>
#include <assert.h>

typedef int (*Op)(int, int, int *);     /* 1 ঠিক, 0 ত্রুটি ফেরত দেয়; ফল পয়েন্টারে */

static int op_add(int a, int b, int *r) { *r = a + b; return 1; }
static int op_sub(int a, int b, int *r) { *r = a - b; return 1; }
static int op_mul(int a, int b, int *r) { *r = a * b; return 1; }
static int op_div(int a, int b, int *r) { if (b == 0) return 0; *r = a / b; return 1; }
static int op_mod(int a, int b, int *r) { if (b == 0) return 0; *r = a % b; return 1; }

typedef struct { char symbol; Op fn; } Entry;

static const Entry TABLE[] = {
    {'+', op_add}, {'-', op_sub}, {'*', op_mul}, {'/', op_div}, {'%', op_mod},
};

int calculate(int a, char op, int b, int *result)
{
    int n = sizeof TABLE / sizeof TABLE[0];
    for (int i = 0; i < n; i++)
        if (TABLE[i].symbol == op)
            return TABLE[i].fn(a, b, result);   /* পয়েন্টারের মাধ্যমে ডাকো */
    return 0;                                   /* অজানা অপারেটর */
}

int main(void)
{
    int r;
    assert(calculate(8, '+', 2, &r) && r == 10);
    assert(calculate(8, '-', 2, &r) && r == 6);
    assert(calculate(8, '*', 2, &r) && r == 16);
    assert(calculate(8, '/', 3, &r) && r == 2);
    assert(calculate(8, '%', 3, &r) && r == 2);
    assert(!calculate(8, '/', 0, &r));          /* শূন্য দিয়ে ভাগ */
    assert(!calculate(8, '^', 2, &r));          /* অজানা op */
    printf("p34 OK\n");
    return 0;
}
