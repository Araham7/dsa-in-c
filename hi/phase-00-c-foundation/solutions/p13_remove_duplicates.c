/* प्रश्न 13: क्रमबद्ध ऐरे से डुप्लिकेट उसी जगह हटाएँ।
 *             नई लंबाई लौटाएँ; पहले 'len' एलिमेंट अद्वितीय हैं।
 *             [1 1 2 2 2 3]  ->  [1 2 3], len = 3
 *
 * तरीका (दो पॉइंटर / "slow-fast"):
 *   'write' बताता है अगला अद्वितीय मान कहाँ जाएगा।
 *   'read' हर एलिमेंट स्कैन करता है। जब a[read] आख़िरी लिखे मान से अलग हो,
 *   उसे a[write] में कॉपी करें और write आगे बढ़ाएँ।
 * समय O(n), जगह O(1)
 */
#include <stdio.h>
#include <assert.h>

int remove_duplicates(int *a, int n)
{
    if (n == 0) return 0;
    int write = 1;                        /* a[0] हमेशा रखा जाता है */
    for (int read = 1; read < n; read++) {
        if (a[read] != a[write - 1])      /* नया मान मिला */
            a[write++] = a[read];
    }
    return write;
}

int main(void)
{
    int a[] = {1, 1, 2, 2, 2, 3};
    int len = remove_duplicates(a, 6);
    assert(len == 3 && a[0] == 1 && a[1] == 2 && a[2] == 3);

    int b[] = {5, 5, 5};
    assert(remove_duplicates(b, 3) == 1);

    int c[] = {1, 2, 3};
    assert(remove_duplicates(c, 3) == 3);
    printf("p13 OK\n");
    return 0;
}
