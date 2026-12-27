/*
 * 05_fast_slow_pointers.c
 * -----------------------
 * Topic : Two pointers moving in the SAME direction ("read/write" or "slow/fast").
 *
 *   'read' scans every element; 'write' marks where the next KEPT element goes.
 *   Elements are compacted to the front in one pass: O(n) time, O(1) space,
 *   and the relative order of kept elements is preserved (stable).
 *
 *   move zeros to the end: [0 1 0 3 12]
 *     read finds 1  -> a[0]=1  write=1
 *     read finds 3  -> a[1]=3  write=2
 *     read finds 12 -> a[2]=12 write=3
 *     fill a[3..4] with 0 -> [1 3 12 0 0]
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

/* sorted array: keep at most 2 copies of each value */
int keep_at_most_two(int *a, int n)
{
    int write = 0;
    for (int read = 0; read < n; read++)
        if (write < 2 || a[read] != a[write - 2])   /* compare with the element 2 slots back */
            a[write++] = a[read];
    return write;
}

/* partition: all evens first (order not kept), using swaps */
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
