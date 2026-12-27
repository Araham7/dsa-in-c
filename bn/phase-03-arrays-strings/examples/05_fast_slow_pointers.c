/*
 * 05_fast_slow_pointers.c
 * -----------------------
 * বিষয় : একই দিকে চলা two pointers ("read/write" বা "slow/fast")।
 *
 *   'read' প্রতিটি উপাদান স্ক্যান করে; 'write' জানায় পরের রাখা উপাদান কোথায় যাবে।
 *   উপাদানগুলো এক পাসে সামনে জড়ো হয়: O(n) সময়, O(1) জায়গা,
 *   আর রাখা উপাদানের আপেক্ষিক ক্রম বজায় থাকে (stable)।
 *
 *   শূন্যগুলো শেষে পাঠাও: [0 1 0 3 12]
 *     read 1 পায়  -> a[0]=1  write=1
 *     read 3 পায়  -> a[1]=3  write=2
 *     read 12 পায় -> a[2]=12 write=3
 *     a[3..4] 0 দিয়ে ভরো -> [1 3 12 0 0]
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

/* sorted অ্যারে: প্রতিটি মানের সর্বোচ্চ 2টি কপি রাখো */
int keep_at_most_two(int *a, int n)
{
    int write = 0;
    for (int read = 0; read < n; read++)
        if (write < 2 || a[read] != a[write - 2])   /* 2 ঘর পেছনের উপাদানের সাথে তুলনা করো */
            a[write++] = a[read];
    return write;
}

/* partition: সব জোড় আগে (ক্রম থাকে না), অদলবদল দিয়ে */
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
