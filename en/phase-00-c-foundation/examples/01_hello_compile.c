/*
 * 01_hello_compile.c
 * ------------------
 * Topic : Your first program, how compilation works, printf format specifiers.
 *
 * Compile : gcc -Wall -Wextra -g 01_hello_compile.c -o hello
 * Run     : ./hello
 *
 * -Wall -Wextra : turn on (almost) all warnings. ALWAYS use them.
 * -g            : add debug information so gdb/valgrind can show line numbers.
 * -o hello      : name of the output executable.
 */

#include <stdio.h>   /* gives us printf() and scanf() */

int main(void)       /* program execution always starts at main() */
{
    int    age    = 23;        /* integer                      */
    double weight = 68.5;      /* floating point (double prec) */
    char   grade  = 'A';       /* a single character           */
    char   name[] = "Araham";  /* a string = array of chars    */

    /* printf uses "format specifiers" to know how to print each value */
    printf("Hello, DSA in C!\n");          /* \n = new line              */
    printf("Name   : %s\n", name);         /* %s  -> string              */
    printf("Age    : %d\n", age);          /* %d  -> int                 */
    printf("Weight : %.2f\n", weight);     /* %.2f-> double, 2 decimals  */
    printf("Grade  : %c\n", grade);        /* %c  -> char                */
    printf("Size of int is %zu bytes\n", sizeof(int)); /* %zu -> size_t  */

    return 0;   /* 0 tells the operating system "finished successfully" */
}
