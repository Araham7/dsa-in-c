/* সমস্যা 28: প্রতিটি ফাংশনের সময় ও স্পেস জটিলতা বলো, তারপর
 *             সর্বোচ্চ রিকার্শন গভীরতা মাপো।
 *   (a) print_down(n): n প্রিন্ট করে, print_down(n-1) ডাকে   সময় O(n),   জায়গা O(n)
 *   (b) halve(n):     halve(n/2) ডাকে                   সময় O(log n), জায়গা O(log n)
 *   (c) fib(n):       fib(n-1) + fib(n-2) ডাকে          সময় O(phi^n), জায়গা O(n)
 *       -> যেকোনো সময় কল ট্রির শুধু একটি পথ স্ট্যাকে থাকে,
 *          তাই সবচেয়ে গভীর স্ট্যাক n ফ্রেমের, যদিও ~phi^n কল হয়।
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
