/* সমস্যা 03: প্রতিটি অ্যারে এলিমেন্টের ঠিকানা ও মান শুধু পয়েন্টার দিয়ে প্রিন্ট করো
 *             ([] ইনডেক্সিং নয়)। তারপর যাচাই করো প্রতিটি ঠিকানা
 *             আগেরটার থেকে sizeof(int) দূরে।
 */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    int arr[] = {11, 22, 33, 44, 55};
    int n = sizeof arr / sizeof *arr;

    int *p = arr;                         /* প্রথম এলিমেন্ট থেকে শুরু */
    for (int i = 0; i < n; i++, p++)      /* p++ sizeof(int) বাইট সরায় */
        printf("element %d: address %p value %d\n", i, (void *)p, *p);

    /* পরপর ঠিকানার মাঝের ফাঁক যাচাই করো */
    for (int *q = arr + 1; q < arr + n; q++) {
        long gap = (char *)q - (char *)(q - 1);   /* বাইটে ফাঁক */
        assert(gap == (long)sizeof(int));
    }
    printf("every gap = %zu bytes\np03 OK\n", sizeof(int));
    return 0;
}
