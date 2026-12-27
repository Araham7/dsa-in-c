/*
 * 18_const_and_pointers.c
 * -----------------------
 * विषय : पॉइंटर के साथ const। डिक्लेरेशन दाएँ से बाएँ पढ़ें।
 *
 *   const int *p;        p एक const int का पॉइंटर  -> *p नहीं बदल सकते, p खिसका सकते हैं
 *   int *const p;        p int का const पॉइंटर     -> *p बदल सकते हैं, p नहीं खिसका सकते
 *   const int *const p;  दोनों तय
 *
 * जिन पैरामीटर को फ़ंक्शन सिर्फ़ पढ़ता है उन पर 'const' लगाएँ: यह इरादा बताता है और
 * कंपाइलर ग़लती से लिखने को पकड़ लेता है।
 */

#include <stdio.h>

int sum(const int *arr, int n)     /* वादा: हम arr नहीं बदलेंगे */
{
    int s = 0;
    for (int i = 0; i < n; i++)
        s += arr[i];
    /* arr[0] = 5;   <- const के कारण कंपाइल त्रुटि */
    return s;
}

int main(void)
{
    int a = 1, b = 2;

    const int *p1 = &a;   /* const का पॉइंटर */
    /* *p1 = 10;          त्रुटि: p1 के ज़रिए मान केवल-पढ़ने-योग्य है */
    p1 = &b;              /* ठीक: पॉइंटर ख़ुद खिसक सकता है */
    printf("*p1 = %d\n", *p1);

    int *const p2 = &a;   /* const पॉइंटर */
    *p2 = 10;             /* ठीक: मान बदल सकता है */
    /* p2 = &b;           त्रुटि: पॉइंटर नहीं खिसक सकता */
    printf("a = %d\n", a);

    const int *const p3 = &b;
    printf("*p3 = %d (neither value nor pointer can change)\n", *p3);

    int arr[] = {1, 2, 3, 4};
    printf("sum = %d\n", sum(arr, 4));

    /* स्थिरांकों के लिए #define बनाम const */
    #define MAX_SIZE 100          /* प्रीप्रोसेसर द्वारा टेक्स्ट बदलाव, कोई टाइप नहीं */
    const int max_users = 50;     /* एक असली टाइप वाला, केवल-पढ़ने-योग्य वेरिएबल           */
    printf("MAX_SIZE=%d max_users=%d\n", MAX_SIZE, max_users);
    return 0;
}
