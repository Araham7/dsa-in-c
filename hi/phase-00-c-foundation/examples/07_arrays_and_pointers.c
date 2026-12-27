/*
 * 07_arrays_and_pointers.c
 * ------------------------
 * विषय : ऐरे बनाम पॉइंटर। "Array decay"। फ़ंक्शन को ऐरे भेजना।
 *
 * मुख्य नियम:
 *   1. ज़्यादातर एक्सप्रेशन में ऐरे का नाम अपने पहले एलिमेंट के पॉइंटर में "decay" होता है।
 *   2. sizeof(array) पूरे ऐरे का आकार देता है - पर सिर्फ़ वहाँ जहाँ ऐरे घोषित हुआ।
 *   3. फ़ंक्शन के अंदर ऐरे पैरामीटर असल में पॉइंटर है, इसलिए sizeof
 *      पॉइंटर का आकार (8) देता है। इसी लिए हम लंबाई 'n' हमेशा अलग से भेजते हैं।
 *   4. ऐरे के नाम में असाइन नहीं कर सकते (arr = other; त्रुटि है), पर
 *      पॉइंटर को दोबारा कहीं और इशारा करा सकते हैं।
 */

#include <stdio.h>

/* पैरामीटर के रूप में 'int arr[]' और 'int *arr' का अर्थ बिल्कुल एक है */
void print_array(const int arr[], int n)
{
    /* gcc यहाँ चेतावनी भी देता है (-Wsizeof-array-argument): यही तो जाल है */
    printf("  inside function sizeof(arr) = %zu  (just a pointer!)\n", sizeof(arr));
    printf("  elements: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* ऐरे पॉइंटर से जाते हैं, इसलिए फ़ंक्शन कॉलर का ऐरे बदल सकता है */
void double_all(int *arr, int n)
{
    for (int i = 0; i < n; i++)
        arr[i] *= 2;
}

int sum_with_pointer(const int *start, const int *end)
{
    int s = 0;
    for (const int *p = start; p < end; p++)   /* पॉइंटर-शैली लूप */
        s += *p;
    return s;
}

int main(void)
{
    int arr[5] = {1, 2, 3, 4, 5};
    int n = (int)(sizeof(arr) / sizeof(arr[0]));   /* एलिमेंट गिनने की तरकीब */

    printf("sizeof(arr) in main = %zu bytes, n = %d\n", sizeof(arr), n);
    print_array(arr, n);

    double_all(arr, n);
    printf("after double_all:\n");
    print_array(arr, n);

    /* arr[i] की परिभाषा *(arr + i) है। इसलिए ये एक जैसे हैं: */
    printf("arr[2] = %d, *(arr+2) = %d, 2[arr] = %d (legal but don't do it!)\n",
           arr[2], *(arr + 2), 2[arr]);

    printf("sum = %d\n", sum_with_pointer(arr, arr + n));

    /* आधा इनिशियलाइज़ ऐरे: बाक़ी एलिमेंट 0 हो जाते हैं */
    int zeros[6] = {9};
    printf("zeros: ");
    for (int i = 0; i < 6; i++) printf("%d ", zeros[i]);
    printf("\n");

    /* सब-ऐरे भेजना: बस बीच का पॉइंटर भेज दें */
    printf("sub-array from index 2:\n");
    print_array(arr + 2, 3);
    return 0;
}
