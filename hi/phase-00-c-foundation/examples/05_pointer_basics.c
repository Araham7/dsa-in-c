/*
 * 05_pointer_basics.c
 * -------------------
 * विषय : पॉइंटर क्या है: एक वेरिएबल जो मेमोरी एड्रेस रखता है।
 *
 *   int x = 42;          int *p = &x;
 *
 *   address 1000         address 2000
 *   +--------+           +--------+
 *   |   42   |  <------- |  1000  |
 *   +--------+           +--------+
 *       x                    p
 *
 *   &x  -> "x का एड्रेस"             = 1000
 *   p   -> p में रखा मान            = 1000
 *   *p  -> "एड्रेस p पर मान"        = 42   (इसे DEREFERENCING कहते हैं)
 *   &p  -> स्वयं p का एड्रेस         = 2000
 */

#include <stdio.h>

int main(void)
{
    int x = 42;
    int *p = &x;              /* p "int का पॉइंटर" है, x के एड्रेस से इनिशियलाइज़ किया */

    printf("x   = %d\n", x);
    printf("&x  = %p\n", (void *)&x);    /* %p एड्रेस प्रिंट करता है; void* में कास्ट करें */
    printf("p   = %p   (same as &x)\n", (void *)p);
    printf("*p  = %d   (value at that address)\n", *p);
    printf("&p  = %p   (p has its own address)\n", (void *)&p);

    *p = 100;                 /* पॉइंटर के ज़रिए लिखने से x बदलता है */
    printf("after *p = 100, x = %d\n", x);

    /* पॉइंटर को किसी दूसरे वेरिएबल की ओर मोड़ सकते हैं */
    int y = 7;
    p = &y;
    printf("p now points to y, *p = %d\n", *p);

    /* NULL पॉइंटर: "किसी चीज़ की ओर इशारा नहीं करता"। इसे सुरक्षित 'ख़ाली' मान की तरह इस्तेमाल करें। */
    int *q = NULL;
    if (q == NULL)
        printf("q is NULL, so we must NOT dereference it (*q would crash)\n");

    /* अलग टाइप के पॉइंटर: टाइप कंपाइलर को बताता है कि dereference करते समय
       कितने बाइट पढ़ने हैं। */
    double d = 3.14;
    double *pd = &d;
    char c = 'Z';
    char *pc = &c;
    printf("*pd = %.2f, *pc = %c\n", *pd, *pc);
    printf("sizeof(pd)=%zu sizeof(pc)=%zu  (all pointers same size on a machine)\n",
           sizeof(pd), sizeof(pc));

    return 0;
}
