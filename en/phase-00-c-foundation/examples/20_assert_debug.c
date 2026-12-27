/*
 * 20_assert_debug.c
 * -----------------
 * Topic : assert() to catch bugs early, and a DEBUG print macro.
 *
 * assert(condition): if condition is false, program stops and prints
 * file + line. Disabled when compiled with -DNDEBUG (release builds).
 *
 * Compile with debug prints ON:  gcc -Wall -DDEBUG 20_assert_debug.c
 */

#include <stdio.h>
#include <assert.h>

#ifdef DEBUG
  /* ##__VA_ARGS__ lets the macro take any number of printf arguments */
  #define DBG(fmt, ...) fprintf(stderr, "[DEBUG %s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#else
  #define DBG(fmt, ...) ((void)0)     /* compiles to nothing */
#endif

int get(const int *arr, int n, int i)
{
    assert(arr != NULL);              /* precondition checks */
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

    /* Tiny self-test: assert expected results (this is how we test our DSA code) */
    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
    printf("all asserts passed\n");

    /* get(a, 5, 7);   <- un-comment: program aborts with "Assertion failed" */
    return 0;
}
