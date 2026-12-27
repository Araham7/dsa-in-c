/*
 * 05_fast_slow_pointers.c
 * -----------------------
 * Topic : EK HI disha mein chalne wale two pointers ("read/write" ya "slow/fast").
 *
 *   'read' har element scan karta hai; 'write' batata hai agla RAKHA element kahan jaayega.
 *   Elements ek pass mein aage sikod diye jaate hain: O(n) time, O(1) space,
 *   aur rakhe elements ka aapsi kram bana rehta hai (stable).
 *
 *   zeros ko aakhir mein bhejo: [0 1 0 3 12]
 *     read ko 1 milta hai  -> a[0]=1  write=1
 *     read ko 3 milta hai  -> a[1]=3  write=2
 *     read ko 12 milta hai -> a[2]=12 write=3
 *     a[3..4] ko 0 se bharo -> [1 3 12 0 0]
 */

#include <stdio.h>
#include <assert.h>

void move_zeros(int *a, int n)
{
    int write = 0;
    for (int read = 0; read < n; read++)
        if (a[read] != 0) a[write++] = a[read];
    while (write < n) a[write++] = 0;
}

/* sorted array: har value ki zyada se zyada 2 copies rakho */
int keep_at_most_two(int *a, int n)
{
    int write = 0;
    for (int read = 0; read < n; read++)
        if (write < 2 || a[read] != a[write - 2])   /* 2 jagah peeche wale element se compare karo */
            a[write++] = a[read];
    return write;
}

/* partition: saare even pehle (kram nahi rehta), swaps se */
void evens_first(int *a, int n)
{
    int write = 0;
    for (int read = 0; read < n; read++)
        if (a[read] % 2 == 0) {
            int t = a[read]; a[read] = a[write]; a[write] = t;
            write++;
        }
}

int main(void)
{
    int a[] = {0, 1, 0, 3, 12};
    move_zeros(a, 5);
    int e[] = {1, 3, 12, 0, 0};
    for (int i = 0; i < 5; i++) assert(a[i] == e[i]);
    printf("move_zeros -> 1 3 12 0 0\n");

    int b[] = {1, 1, 1, 2, 2, 3, 3, 3, 3};
    int m = keep_at_most_two(b, 9);
    printf("at most two: ");
    for (int i = 0; i < m; i++) printf("%d ", b[i]);
    printf("\n");
    assert(m == 6);

    int c[] = {3, 8, 5, 2, 7, 4};
    evens_first(c, 6);
    for (int i = 0; i < 3; i++) assert(c[i] % 2 == 0);
    printf("evens first: %d %d %d | %d %d %d\n", c[0], c[1], c[2], c[3], c[4], c[5]);
    return 0;
}
