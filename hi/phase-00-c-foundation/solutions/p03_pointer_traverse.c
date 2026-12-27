/* प्रश्न 03: हर ऐरे एलिमेंट का एड्रेस और मान सिर्फ़ पॉइंटर से प्रिंट करें
 *             ([] इंडेक्सिंग नहीं)। फिर जाँचें कि हर एड्रेस
 *             पिछले से sizeof(int) के अंतर पर है।
 */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    int arr[] = {11, 22, 33, 44, 55};
    int n = sizeof arr / sizeof *arr;

    int *p = arr;                         /* पहले एलिमेंट से शुरू */
    for (int i = 0; i < n; i++, p++)      /* p++ sizeof(int) बाइट खिसकाता है */
        printf("element %d: address %p value %d\n", i, (void *)p, *p);

    /* लगातार एड्रेस के बीच का अंतर जाँचें */
    for (int *q = arr + 1; q < arr + n; q++) {
        long gap = (char *)q - (char *)(q - 1);   /* बाइट में अंतर */
        assert(gap == (long)sizeof(int));
    }
    printf("every gap = %zu bytes\np03 OK\n", sizeof(int));
    return 0;
}
