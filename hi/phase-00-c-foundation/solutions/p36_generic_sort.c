/* प्रश्न 36: qsort जैसे ही सिग्नेचर वाला अपना जेनेरिक सॉर्ट लिखें:
 *     void my_sort(void *base, size_t n, size_t size,
 *                  int (*cmp)(const void *, const void *));
 * अंदर insertion sort इस्तेमाल करें (फ़ेज़ 5 इसे विस्तार से समझाता है)।
 * इसे int, double, स्ट्रिंग और struct पर जाँचें।
 *
 * कच्चे बाइट के साथ insertion sort:
 *   i = 1..n-1 के लिए: एलिमेंट i को temp बफ़र में कॉपी करें, बड़े
 *   एलिमेंटों को एक स्लॉट दाएँ खिसकाएँ, temp को ख़ाली जगह में डालें।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void my_sort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *))
{
    if (n < 2) return;
    char *a = base;
    char *key = malloc(size);                 /* एक एलिमेंट के लिए temp जगह */
    if (!key) return;
    for (size_t i = 1; i < n; i++) {
        memcpy(key, a + i * size, size);      /* key = a[i] */
        size_t j = i;
        while (j > 0 && cmp(a + (j - 1) * size, key) > 0) {
            memcpy(a + j * size, a + (j - 1) * size, size);   /* दाएँ खिसकाएँ */
            j--;
        }
        memcpy(a + j * size, key, size);      /* key रखें */
    }
    free(key);
}

static int cmp_int(const void *x, const void *y)
{
    int a = *(const int *)x, b = *(const int *)y;
    return (a > b) - (a < b);
}
static int cmp_double(const void *x, const void *y)
{
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}
static int cmp_str(const void *x, const void *y)
{
    return strcmp(*(const char *const *)x, *(const char *const *)y);
}
typedef struct { int id; double price; } Item;
static int cmp_item_price(const void *x, const void *y)
{
    return cmp_double(&((const Item *)x)->price, &((const Item *)y)->price);
}

int main(void)
{
    int a[] = {5, 2, 9, 1, 5, 6};
    my_sort(a, 6, sizeof a[0], cmp_int);
    for (int i = 1; i < 6; i++) assert(a[i - 1] <= a[i]);

    double d[] = {3.3, -1.0, 2.2};
    my_sort(d, 3, sizeof d[0], cmp_double);
    assert(d[0] == -1.0 && d[2] == 3.3);

    const char *s[] = {"pear", "apple", "mango"};
    my_sort(s, 3, sizeof s[0], cmp_str);
    assert(strcmp(s[0], "apple") == 0 && strcmp(s[2], "pear") == 0);

    Item it[] = { {1, 99.5}, {2, 10.0}, {3, 45.25} };
    my_sort(it, 3, sizeof it[0], cmp_item_price);
    assert(it[0].id == 2 && it[1].id == 3 && it[2].id == 1);

    for (int i = 0; i < 6; i++) printf("%d ", a[i]);
    printf("| %s %s %s\np36 OK\n", s[0], s[1], s[2]);
    return 0;
}
