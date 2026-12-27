/* Problem 28: State the TIME and SPACE complexity of each function, then
 *             measure the maximum recursion depth.
 *   (a) print_down(n): prints n, calls print_down(n-1)   time O(n),   space O(n)
 *   (b) halve(n):     calls halve(n/2)                   time O(log n), space O(log n)
 *   (c) fib(n):       calls fib(n-1) + fib(n-2)          time O(phi^n), space O(n)
 *       -> only ONE path of the call tree is on the stack at any time,
 *          so the deepest stack is n frames even though there are ~phi^n calls.
 */
#include <stdio.h>
#include <assert.h>

static int depth, maxd;
#define ENTER() do { if (++depth > maxd) maxd = depth; } while (0)
#define LEAVE() (depth--)

void down(int n)  { ENTER(); if (n > 0) down(n - 1); LEAVE(); }
void halve(int n) { ENTER(); if (n > 1) halve(n / 2); LEAVE(); }
long long fib(int n) { ENTER(); long long r = n < 2 ? n : fib(n - 1) + fib(n - 2); LEAVE(); return r; }

int main(void)
{
    depth = maxd = 0; down(5000);     assert(maxd == 5001);
    printf("down(5000)   max depth %d\n", maxd);
    depth = maxd = 0; halve(1 << 20); assert(maxd == 21);
    printf("halve(2^20)  max depth %d\n", maxd);
    depth = maxd = 0; fib(25);        assert(maxd == 25);
    printf("fib(25)      max depth %d (but ~250,000 calls)\n", maxd);
    printf("p28 OK\n");
    return 0;
}
