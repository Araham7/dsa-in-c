/*
 * 16_function_pointers.c
 * ----------------------
 * विषय : फ़ंक्शनों के पॉइंटर। कॉलबैक, कम्पेरेटर (qsort),
 *         और जेनेरिक डेटा स्ट्रक्चर के अंदर "plug-in" व्यवहार के लिए।
 *
 * Syntax:  int (*op)(int, int);
 *          ^     ^      ^
 *          |     |      पैरामीटर टाइप
 *          |     पॉइंटर का नाम (कोष्ठक ज़रूरी हैं)
 *          रिटर्न टाइप
 */

#include <stdio.h>
#include <stdlib.h>   /* qsort */

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }

/* typedef फ़ंक्शन पॉइंटर टाइप को पढ़ने योग्य बनाता है */
typedef int (*BinaryOp)(int, int);

/* एक फ़ंक्शन जो फ़ंक्शन लेता है: "higher-order" फ़ंक्शन / कॉलबैक */
int apply(BinaryOp f, int x, int y)
{
    return f(x, y);
}

/* ऐरे के हर एलिमेंट पर 'transform' लगाएँ */
void map_array(int *arr, int n, int (*transform)(int))
{
    for (int i = 0; i < n; i++)
        arr[i] = transform(arr[i]);
}
int square(int v)  { return v * v; }
int negate(int v)  { return -v; }

/* qsort कम्पेरेटर: दो एलिमेंटों के पॉइंटर const void* के रूप में मिलते हैं।
   a पहले आना चाहिए तो <0, b पहले तो >0, बराबर हो तो 0 लौटाएँ। */
int cmp_ascending(const void *a, const void *b)
{
    int x = *(const int *)a;       /* void* को वापस int* में बदलें फिर पढ़ें */
    int y = *(const int *)b;
    return (x > y) - (x < y);      /* सुरक्षित: x - y के ओवरफ़्लो से बचाता है */
}
int cmp_descending(const void *a, const void *b)
{
    return cmp_ascending(b, a);    /* बस आर्ग्युमेंट स्वैप कर दें */
}

void print(const char *msg, const int *a, int n)
{
    printf("%s", msg);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void)
{
    int (*op)(int, int) = add;     /* फ़ंक्शन का नाम अपने एड्रेस में decay होता है */
    printf("op = add : op(6,3) = %d\n", op(6, 3));
    op = mul;
    printf("op = mul : op(6,3) = %d\n", op(6, 3));

    /* फ़ंक्शन पॉइंटरों का ऐरे = एक छोटा "मेन्यू" / डिस्पैच टेबल */
    BinaryOp table[] = { add, sub, mul };
    const char *names[] = { "add", "sub", "mul" };
    for (int i = 0; i < 3; i++)
        printf("%s(10, 4) = %d\n", names[i], apply(table[i], 10, 4));

    int arr[] = {5, -2, 9, 1, -7, 3};
    int n = sizeof arr / sizeof arr[0];

    qsort(arr, n, sizeof arr[0], cmp_ascending);
    print("qsort ascending : ", arr, n);
    qsort(arr, n, sizeof arr[0], cmp_descending);
    print("qsort descending: ", arr, n);

    map_array(arr, n, square);
    print("after square    : ", arr, n);
    map_array(arr, n, negate);
    print("after negate    : ", arr, n);
    return 0;
}
