/* प्रश्न 34: फ़ंक्शन पॉइंटरों की डिस्पैच टेबल वाला कैलकुलेटर।
 *             ऑपरेटर char (+ - * / %) दिया हो तो सही फ़ंक्शन खोजें
 *             और बुलाएँ। अज्ञात ऑपरेटर या शून्य से भाग -> त्रुटि।
 */
#include <stdio.h>
#include <assert.h>

typedef int (*Op)(int, int, int *);     /* 1 ठीक, 0 त्रुटि लौटाता है; परिणाम पॉइंटर से */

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
            return TABLE[i].fn(a, b, result);   /* पॉइंटर के ज़रिए बुलाएँ */
    return 0;                                   /* अज्ञात ऑपरेटर */
}

int main(void)
{
    int r;
    assert(calculate(8, '+', 2, &r) && r == 10);
    assert(calculate(8, '-', 2, &r) && r == 6);
    assert(calculate(8, '*', 2, &r) && r == 16);
    assert(calculate(8, '/', 3, &r) && r == 2);
    assert(calculate(8, '%', 3, &r) && r == 2);
    assert(!calculate(8, '/', 0, &r));          /* शून्य से भाग */
    assert(!calculate(8, '^', 2, &r));          /* अज्ञात op */
    printf("p34 OK\n");
    return 0;
}
