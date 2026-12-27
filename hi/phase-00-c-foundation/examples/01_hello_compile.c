/*
 * 01_hello_compile.c
 * ------------------
 * विषय : आपका पहला प्रोग्राम, कंपाइलेशन कैसे काम करता है, printf फ़ॉर्मेट स्पेसिफ़ायर।
 *
 * Compile : gcc -Wall -Wextra -g 01_hello_compile.c -o hello
 * चलाएँ   : ./hello
 *
 * -Wall -Wextra : (लगभग) सभी चेतावनियाँ चालू करें। हमेशा इस्तेमाल करें।
 * -g            : डिबग जानकारी जोड़ें ताकि gdb/valgrind लाइन नंबर दिखा सकें।
 * -o hello      : आउटपुट एक्ज़िक्यूटेबल का नाम।
 */

#include <stdio.h>   /* हमें printf() और scanf() देता है */

int main(void)       /* प्रोग्राम हमेशा main() से चलना शुरू होता है */
{
    int    age    = 23;        /* पूर्णांक                      */
    double weight = 68.5;      /* फ़्लोटिंग पॉइंट (double precision) */
    char   grade  = 'A';       /* एक अकेला कैरेक्टर           */
    char   name[] = "Araham";  /* स्ट्रिंग = कैरेक्टरों का ऐरे    */

    /* printf "फ़ॉर्मेट स्पेसिफ़ायर" से जानता है कि हर मान कैसे प्रिंट करना है */
    printf("Hello, DSA in C!\n");          /* \n = नई लाइन              */
    printf("Name   : %s\n", name);         /* %s  -> string              */
    printf("Age    : %d\n", age);          /* %d  -> int                 */
    printf("Weight : %.2f\n", weight);     /* %.2f-> double, 2 दशमलव  */
    printf("Grade  : %c\n", grade);        /* %c  -> char                */
    printf("Size of int is %zu bytes\n", sizeof(int)); /* %zu -> size_t  */

    return 0;   /* 0 ऑपरेटिंग सिस्टम को बताता है "सफलतापूर्वक समाप्त" */
}
