/* উদাহরণ 01: Direct-address table - "নিখুঁত" hash table।
 *
 * Key ছোট পূর্ণসংখ্যা হলে (0..K-1), key-ই index:
 *     table[key] = value         O(1), collision নেই, hash function নেই।
 * বাস্তব জীবন: board-এ ঝোলানো হোটেলের ঘরের চাবি যেখানে hook নম্বর = ঘর নম্বর।
 *
 * এখানে দেখানো হয়েছে:
 *   1. count অ্যারে দিয়ে একটি ক্লাসের নম্বর (0..100) গোনা
 *   2. ছোট হাতের অক্ষরের "seen" table - প্রথম পুনরাবৃত্ত অক্ষর
 *   3. key বড় হলে এটি কেন কাজ বন্ধ করে (phone number, string)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int main(void)
{
    /* 1. নম্বরের histogram: key = নম্বর (0..100), value = কতজন ছাত্র পেয়েছে */
    int marks[] = {72, 85, 72, 90, 85, 72, 100, 0, 55};
    int n = sizeof marks / sizeof marks[0];
    int count[101] = {0};                     /* প্রতিটি সম্ভাব্য key-এর জন্য একটি slot */
    for (int i = 0; i < n; i++) count[marks[i]]++;
    printf("students with 72: %d, with 85: %d, with 99: %d\n", count[72], count[85], count[99]);
    assert(count[72] == 3 && count[85] == 2 && count[99] == 0);

    /* 2. প্রথম পুনরাবৃত্ত অক্ষর - table মনে রাখে আমরা কী দেখেছি */
    const char *s = "programming";
    int seen[26] = {0};
    char first = 0;
    for (const char *p = s; *p; p++) {
        if (seen[*p - 'a']) { first = *p; break; }
        seen[*p - 'a'] = 1;
    }
    printf("first repeated letter in \"%s\": %c\n", s, first);
    assert(first == 'r');

    /* 3. সীমা: ভারতীয় mobile নম্বরে 10টি অঙ্ক -> 10^10 সম্ভাব্য key।
     *    Int-এর direct table-এ 40 GB লাগবে, যদিও আমরা মাত্র 100টি contact রাখি।
     *    তাই আমাদের HASHING দরকার: বিশাল key space ছোট table-এ সংকুচিত করো। */
    printf("direct table for 10-digit phone numbers would need %.0f GB of ints\n", 1e10 * sizeof(int) / 1e9);
    return 0;
}
