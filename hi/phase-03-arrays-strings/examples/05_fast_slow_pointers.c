/*
 * 05_fast_slow_pointers.c
 * -----------------------
 * विषय : एक ही दिशा में चलने वाले two pointers ("read/write" या "slow/fast")।
 *
 *   'read' हर तत्व स्कैन करता है; 'write' बताता है अगला रखा तत्व कहाँ जाएगा।
 *   तत्व एक पास में आगे सिकोड़ दिए जाते हैं: O(n) समय, O(1) स्थान,
 *   और रखे तत्वों का आपसी क्रम बना रहता है (stable)।
 *
 *   शून्यों को अंत में भेजें: [0 1 0 3 12]
 *     read को 1 मिलता है  -> a[0]=1  write=1
 *     read को 3 मिलता है  -> a[1]=3  write=2
 *     read को 12 मिलता है -> a[2]=12 write=3
 *     a[3..4] को 0 से भरें -> [1 3 12 0 0]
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

/* sorted ऐरे: हर मान की अधिकतम 2 प्रतियाँ रखें */
int keep_at_most_two(int *a, int n)
{
    int write = 0;
    for (int read = 0; read < n; read++)
        if (write < 2 || a[read] != a[write - 2])   /* 2 जगह पीछे वाले तत्व से तुलना करें */
            a[write++] = a[read];
    return write;
}

/* partition: सभी सम पहले (क्रम नहीं रहता), स्वैप से */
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
