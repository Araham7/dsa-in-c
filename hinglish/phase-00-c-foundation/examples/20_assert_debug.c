/*
 * 20_assert_debug.c
 * -----------------
 * Topic : bugs jaldi pakadne ke liye assert(), aur ek DEBUG print macro.
 *
 * assert(condition): condition false ho to program ruk jaata hai aur print karta hai
 * file + line. -DNDEBUG ke saath compile karne par band (release builds).
 *
 * Debug prints ON karke compile:  gcc -Wall -DDEBUG 20_assert_debug.c
 */

#include <stdio.h>
#include <assert.h>

#ifdef DEBUG
  /* ##__VA_ARGS__ macro ko kitne bhi printf arguments lene deta hai */
  #define DBG(fmt, ...) fprintf(stderr, "[DEBUG %s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#else
  #define DBG(fmt, ...) ((void)0)     /* kuch bhi compile nahi hota */
#endif

int get(const int *arr, int n, int i)
{
    assert(arr != NULL);              /* pehle ki shart (precondition) checks */
    assert(i >= 0 && i < n);
    DBG("get index %d", i);
    return arr[i];
}

int factorial(int n)
{
    assert(n >= 0);
    int r = 1;
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}

int main(void)
{
    int a[] = {3, 1, 4, 1, 5};
    printf("a[2] = %d\n", get(a, 5, 2));

    /* Chhota self-test: apekshit results assert karo (hum apna DSA code aise hi test karte hain) */
    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
    printf("all asserts passed\n");

    /* get(a, 5, 7);   <- comment hatao: program "Assertion failed" ke saath ruk jaata hai */
    return 0;
}
