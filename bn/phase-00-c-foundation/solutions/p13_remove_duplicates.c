/* সমস্যা 13: সাজানো অ্যারে থেকে পুনরাবৃত্তি নিজের জায়গায় সরাও।
 *             নতুন দৈর্ঘ্য ফেরত দাও; প্রথম 'len'টি এলিমেন্ট অনন্য।
 *             [1 1 2 2 2 3]  ->  [1 2 3], len = 3
 *
 * পদ্ধতি (দুটি পয়েন্টার / "slow-fast"):
 *   'write' দেখায় পরের অনন্য মান কোথায় যাবে।
 *   'read' প্রতিটি এলিমেন্ট স্ক্যান করে। a[read] শেষ লেখা মান থেকে আলাদা হলে
 *   সেটা a[write]-এ কপি করে write এগোও।
 * সময় O(n), জায়গা O(1)
 */
#include <stdio.h>
#include <assert.h>

int remove_duplicates(int *a, int n)
{
    if (n == 0) return 0;
    int write = 1;                        /* a[0] সবসময় থাকে */
    for (int read = 1; read < n; read++) {
        if (a[read] != a[write - 1])      /* নতুন মান পাওয়া গেল */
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
