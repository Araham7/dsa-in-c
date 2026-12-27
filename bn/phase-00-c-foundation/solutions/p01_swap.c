/* সমস্যা 01: পয়েন্টার দিয়ে দুটি পূর্ণসংখ্যা অদলবদল করো।
 * পদ্ধতি : ঠিকানা পাঠাও; একটি মান রাখতে অস্থায়ী ব্যবহার করো।
 * Time O(1), Space O(1)
 */
#include <stdio.h>
#include <assert.h>

void swap(int *a, int *b)
{
    int temp = *a;   /* a-র মান রেখে দাও        */
    *a = *b;         /* b-এর মান a-তে কপি করো */
    *b = temp;       /* রাখা মানটি b-তে দাও */
}

/* বোনাস: XOR দিয়ে অস্থায়ী ছাড়া অদলবদল (শুধু তখনই চলে যখন a আর b
 * আলাদা ভেরিয়েবল - দুটো একই int নির্দেশ করলে সেটা 0 হয়ে যায়!) */
void swap_xor(int *a, int *b)
{
    if (a == b) return;      /* aliasing থেকে রক্ষা */
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

int main(void)
{
    int x = 3, y = 8;
    swap(&x, &y);
    assert(x == 8 && y == 3);
    printf("after swap: x=%d y=%d\n", x, y);

    swap_xor(&x, &y);
    assert(x == 3 && y == 8);
    printf("after swap_xor: x=%d y=%d\n", x, y);

    swap_xor(&x, &x);        /* একই ভেরিয়েবল: রক্ষা হলো, মান অপরিবর্তিত */
    assert(x == 3);
    printf("p01 OK\n");
    return 0;
}
