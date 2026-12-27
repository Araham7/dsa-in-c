/*
 * 03_memory_layout.c
 * ------------------
 * विषय : वेरिएबल मेमोरी में कहाँ रहते हैं: TEXT, DATA/BSS (static), HEAP, STACK।
 *
 *   High address  +------------------+
 *                 |      STACK       |  लोकल वेरिएबल, फ़ंक्शन कॉल (नीचे बढ़ता है)
 *                 |        |         |
 *                 |        v         |
 *                 |                  |
 *                 |        ^         |
 *                 |        |         |
 *                 |       HEAP       |  malloc()/free() मेमोरी (ऊपर बढ़ता है)
 *                 +------------------+
 *                 |   BSS / DATA     |  ग्लोबल और स्टैटिक वेरिएबल
 *                 +------------------+
 *   Low address   |  TEXT / RODATA   |  कंपाइल्ड कोड + केवल-पढ़ने-योग्य डेटा (स्ट्रिंग लिटरल)
 *                 +------------------+
 *
 * हर रन में सटीक एड्रेस बदलते हैं (ASLR सुरक्षा सुविधा) - यह सामान्य है।
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc, free */

int global_counter = 5;       /* DATA सेगमेंट: इनिशियलाइज़ किया ग्लोबल           */
int global_zero;              /* BSS  सेगमेंट: बिना इनिशियलाइज़ किया ग्लोबल (= 0)   */

void show_stack_growth(int depth)
{
    int local = depth;        /* हर कॉल को स्टैक पर अपनी कॉपी मिलती है  */
    printf("  depth %d : local variable at %p\n", depth, (void *)&local);
    if (depth < 3)
        show_stack_growth(depth + 1);   /* गहरा कॉल -> (आम तौर पर) छोटा एड्रेस */
}

int main(void)
{
    static int static_local = 10;          /* static: DATA में रहता है, स्टैक पर नहीं */
    int stack_var = 20;                    /* सामान्य लोकल: स्टैक पर रहता है    */
    int *heap_var = malloc(sizeof(int));   /* हीप से 4 बाइट माँगता है           */

    if (heap_var == NULL) {                /* malloc विफल हो सकता है -> हमेशा जाँचें     */
        printf("malloc failed\n");
        return 1;
    }
    *heap_var = 30;

    /* (कोड के एड्रेस फ़ंक्शन पॉइंटर हैं; उन्हें %p से प्रिंट करना
       पोर्टेबल C नहीं है, इसलिए हम एक स्ट्रिंग लिटरल दिखाते हैं, जो मेमोरी के
       केवल-पढ़ने-योग्य हिस्से में कोड के बिल्कुल पास रहता है।) */
    printf("RODATA: string literal       at %p\n", (void *)"hello");
    printf("DATA  : global_counter       at %p\n", (void *)&global_counter);
    printf("BSS   : global_zero (=%d)     at %p\n", global_zero, (void *)&global_zero);
    printf("DATA  : static_local         at %p\n", (void *)&static_local);
    printf("HEAP  : *heap_var            at %p\n", (void *)heap_var);
    printf("STACK : stack_var            at %p\n", (void *)&stack_var);

    printf("\nStack frames of recursive calls:\n");
    show_stack_growth(1);

    free(heap_var);    /* हीप मेमोरी वापस करें। स्टैक मेमोरी अपने आप मुक्त होती है। */
    return 0;
}
