/*
 * 01_hello_compile.c
 * ------------------
 * Topic : Aapka pehla program, compilation kaise kaam karta hai, printf format specifiers.
 *
 * Compile : gcc -Wall -Wextra -g 01_hello_compile.c -o hello
 * Chalao  : ./hello
 *
 * -Wall -Wextra : (lagbhag) saari warnings on karo. HAMESHA use karo.
 * -g            : debug info jodo taaki gdb/valgrind line numbers dikha sakein.
 * -o hello      : output executable ka naam.
 */

#include <stdio.h>   /* hamein printf() aur scanf() deta hai */

int main(void)       /* program hamesha main() se chalna shuru hota hai */
{
    int    age    = 23;        /* integer                      */
    double weight = 68.5;      /* floating point (double precision) */
    char   grade  = 'A';       /* ek single character           */
    char   name[] = "Araham";  /* string = chars ka array    */

    /* printf "format specifiers" se jaanta hai ki har value kaise print karni hai */
    printf("Hello, DSA in C!\n");          /* \n = nayi line              */
    printf("Name   : %s\n", name);         /* %s  -> string              */
    printf("Age    : %d\n", age);          /* %d  -> int                 */
    printf("Weight : %.2f\n", weight);     /* %.2f-> double, 2 decimal  */
    printf("Grade  : %c\n", grade);        /* %c  -> char                */
    printf("Size of int is %zu bytes\n", sizeof(int)); /* %zu -> size_t  */

    return 0;   /* 0 operating system ko batata hai "safalta se khatam hua" */
}
