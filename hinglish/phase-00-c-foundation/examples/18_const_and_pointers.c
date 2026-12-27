/*
 * 18_const_and_pointers.c
 * -----------------------
 * Topic : Pointers ke saath const. Declarations DAAYEIN SE BAAYEIN padho.
 *
 *   const int *p;        p ek const int ka pointer  -> *p nahi badal sakte, p KHISKA sakte ho
 *   int *const p;        p int ka const pointer     -> *p BADAL sakte ho, p nahi khiska sakte
 *   const int *const p;  dono tay
 *
 * Jo parameters function sirf PADHTA hai unpar 'const' lagao: ye irada batata hai aur
 * compiler galti se likhne ko pakad leta hai.
 */

#include <stdio.h>

int sum(const int *arr, int n)     /* vaada: hum arr nahi badlenge */
{
    int s = 0;
    for (int i = 0; i < n; i++)
        s += arr[i];
    /* arr[0] = 5;   <- const ki wajah se compile ERROR */
    return s;
}

int main(void)
{
    int a = 1, b = 2;

    const int *p1 = &a;   /* const ka pointer */
    /* *p1 = 10;          error: p1 ke through value read-only hai */
    p1 = &b;              /* OK: pointer khud khisak sakta hai */
    printf("*p1 = %d\n", *p1);

    int *const p2 = &a;   /* const pointer */
    *p2 = 10;             /* OK: value badal sakti hai */
    /* p2 = &b;           error: pointer nahi khisak sakta */
    printf("a = %d\n", a);

    const int *const p3 = &b;
    printf("*p3 = %d (neither value nor pointer can change)\n", *p3);

    int arr[] = {1, 2, 3, 4};
    printf("sum = %d\n", sum(arr, 4));

    /* constants ke liye #define vs const */
    #define MAX_SIZE 100          /* preprocessor dwara text replace, koi type nahi */
    const int max_users = 50;     /* ek asli type wala, read-only variable           */
    printf("MAX_SIZE=%d max_users=%d\n", MAX_SIZE, max_users);
    return 0;
}
