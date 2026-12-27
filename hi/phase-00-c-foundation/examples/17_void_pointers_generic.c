/*
 * 17_void_pointers_generic.c
 * --------------------------
 * विषय : void* = "किसी भी चीज़ का पॉइंटर"। इससे हम एक फ़ंक्शन लिख सकते हैं जो
 *         int, double, struct ... सबके लिए चले (C में जेनेरिक का तरीका)।
 *
 * नियम:
 *   - void* को सीधे dereference नहीं कर सकते (कंपाइलर को आकार नहीं पता)।
 *   - पहले असली टाइप में कास्ट करें, या memcpy से कच्चे बाइट खिसकाएँ।
 *   - एलिमेंट का आकार भेजें ताकि फ़ंक्शन को पता हो कितने बाइट सँभालने हैं।
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>   /* memcpy */

/* जेनेरिक swap: किसी भी टाइप के लिए चलता है क्योंकि यह कच्चे बाइट स्वैप करता है */
void generic_swap(void *a, void *b, size_t size)
{
    unsigned char tmp[64];          /* इस डेमो के छोटे टाइप के लिए पर्याप्त */
    if (size > sizeof tmp) return;  /* डेमो को सुरक्षित रखें */
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}

/* जेनेरिक लीनियर सर्च: इंडेक्स या -1 लौटाता है।
   'equal' एक फ़ंक्शन पॉइंटर है जो जानता है दो एलिमेंटों की तुलना कैसे करनी है। */
int generic_find(const void *base, size_t n, size_t size, const void *key,
                 int (*equal)(const void *, const void *))
{
    const unsigned char *bytes = base;         /* char* से हम बाइट अंकगणित कर सकते हैं */
    for (size_t i = 0; i < n; i++) {
        const void *elem = bytes + i * size;   /* एलिमेंट i का एड्रेस */
        if (equal(elem, key))
            return (int)i;
    }
    return -1;
}

int int_equal(const void *a, const void *b)    { return *(const int *)a == *(const int *)b; }
int double_equal(const void *a, const void *b) { return *(const double *)a == *(const double *)b; }

typedef struct { int id; char name[16]; } Item;
int item_id_equal(const void *a, const void *b)
{
    return ((const Item *)a)->id == ((const Item *)b)->id;
}

int main(void)
{
    int i1 = 1, i2 = 2;
    double d1 = 1.5, d2 = 9.75;
    generic_swap(&i1, &i2, sizeof(int));
    generic_swap(&d1, &d2, sizeof(double));
    printf("ints swapped   : %d %d\n", i1, i2);
    printf("doubles swapped: %.2f %.2f\n", d1, d2);

    int nums[] = {4, 8, 15, 16, 23, 42};
    int key = 16;
    printf("find 16 in ints -> index %d\n",
           generic_find(nums, 6, sizeof(int), &key, int_equal));

    double reals[] = {0.5, 2.25, 3.0};
    double dk = 3.0;
    printf("find 3.0 in doubles -> index %d\n",
           generic_find(reals, 3, sizeof(double), &dk, double_equal));

    Item items[] = { {101, "pen"}, {202, "book"}, {303, "lamp"} };
    Item want = { .id = 202 };
    int idx = generic_find(items, 3, sizeof(Item), &want, item_id_equal);
    printf("find id 202 in items -> index %d (%s)\n", idx, idx >= 0 ? items[idx].name : "-");

    /* C में कोई भी ऑब्जेक्ट पॉइंटर बिना कास्ट के void* में और वापस बदलता है */
    void *vp = &i1;
    int *ip = vp;
    printf("void* round trip: %d\n", *ip);
    return 0;
}
