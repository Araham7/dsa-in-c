/*
 * 04_pass_by_value.c
 * ------------------
 * विषय : C आर्ग्युमेंट BY VALUE (एक कॉपी) भेजता है। कॉलर का वेरिएबल बदलने के लिए
 *         उसका एड्रेस (एक पॉइंटर) भेजना होगा।
 */

#include <stdio.h>

/* x और y की कॉपियाँ मिलती हैं। कॉपियाँ स्वैप करने से मूल पर कोई असर नहीं। */
void swap_wrong(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    printf("  inside swap_wrong : a=%d b=%d (only the copies swapped)\n", a, b);
}

/* एड्रेस मिलते हैं। *a का अर्थ "एड्रेस a पर रखा int"। */
void swap_right(int *a, int *b)
{
    int temp = *a;   /* एड्रेस a पर मान पढ़ें          */
    *a = *b;         /* *b का मान एड्रेस a में लिखें */
    *b = temp;       /* सहेजा गया मान एड्रेस b में लिखें */
}

/* एक से ज़्यादा परिणाम लौटाना: पॉइंटर "आउटपुट पैरामीटर" इस्तेमाल करें। */
void min_max(const int arr[], int n, int *min_out, int *max_out)
{
    *min_out = arr[0];
    *max_out = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < *min_out) *min_out = arr[i];
        if (arr[i] > *max_out) *max_out = arr[i];
    }
}

int main(void)
{
    int x = 10, y = 20;

    swap_wrong(x, y);
    printf("after swap_wrong : x=%d y=%d  <- unchanged!\n", x, y);

    swap_right(&x, &y);          /* & x और y का एड्रेस देता है */
    printf("after swap_right : x=%d y=%d  <- swapped\n", x, y);

    int data[] = {7, 2, 9, 4, 1, 8};
    int lo, hi;
    min_max(data, 6, &lo, &hi);  /* फ़ंक्शन हमारे लिए lo और hi भरता है */
    printf("min=%d max=%d\n", lo, hi);
    return 0;
}
