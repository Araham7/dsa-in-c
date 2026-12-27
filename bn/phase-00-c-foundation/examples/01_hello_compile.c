/*
 * 01_hello_compile.c
 * ------------------
 * বিষয় : তোমার প্রথম প্রোগ্রাম, কম্পাইলেশন কীভাবে কাজ করে, printf ফরম্যাট স্পেসিফায়ার।
 *
 * Compile : gcc -Wall -Wextra -g 01_hello_compile.c -o hello
 * চালাও   : ./hello
 *
 * -Wall -Wextra : (প্রায়) সব সতর্কবার্তা চালু করো। সবসময় ব্যবহার করো।
 * -g            : ডিবাগ তথ্য যোগ করো যাতে gdb/valgrind লাইন নম্বর দেখাতে পারে।
 * -o hello      : আউটপুট এক্সিকিউটেবলের নাম।
 */

#include <stdio.h>   /* আমাদের printf() আর scanf() দেয় */

int main(void)       /* প্রোগ্রাম সবসময় main() থেকে চলা শুরু করে */
{
    int    age    = 23;        /* পূর্ণসংখ্যা                      */
    double weight = 68.5;      /* ফ্লোটিং পয়েন্ট (double precision) */
    char   grade  = 'A';       /* একটি ক্যারেক্টার           */
    char   name[] = "Araham";  /* স্ট্রিং = char-এর অ্যারে    */

    /* printf "ফরম্যাট স্পেসিফায়ার" দিয়ে জানে প্রতিটি মান কীভাবে প্রিন্ট করবে */
    printf("Hello, DSA in C!\n");          /* \n = নতুন লাইন              */
    printf("Name   : %s\n", name);         /* %s  -> string              */
    printf("Age    : %d\n", age);          /* %d  -> int                 */
    printf("Weight : %.2f\n", weight);     /* %.2f-> double, 2 দশমিক  */
    printf("Grade  : %c\n", grade);        /* %c  -> char                */
    printf("Size of int is %zu bytes\n", sizeof(int)); /* %zu -> size_t  */

    return 0;   /* 0 অপারেটিং সিস্টেমকে জানায় "সফলভাবে শেষ" */
}
