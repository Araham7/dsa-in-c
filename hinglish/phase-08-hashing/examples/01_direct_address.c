/* Example 01: Direct-address table - "perfect" hash table.
 *
 * Agar keys chhote integers hain (0..K-1), to key HI index hai:
 *     table[key] = value         O(1), koi collisions nahi, koi hash function nahi.
 * Asli zindagi: board par latki hotel room ki chaabiyan jahan hook number = room number.
 *
 * Yahan dikhaya gaya:
 *   1. count array se ek class ke marks (0..100) ginna
 *   2. chhote letters ke liye "seen" table - pehla dohraya character
 *   3. jab keys badi hon to yeh kaam karna kyun band karta hai (phone numbers, strings)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int main(void)
{
    /* 1. marks ka histogram: key = mark (0..100), value = kitne students ko mila */
    int marks[] = {72, 85, 72, 90, 85, 72, 100, 0, 55};
    int n = sizeof marks / sizeof marks[0];
    int count[101] = {0};                     /* har sambhav key ke liye ek slot */
    for (int i = 0; i < n; i++) count[marks[i]]++;
    printf("students with 72: %d, with 85: %d, with 99: %d\n", count[72], count[85], count[99]);
    assert(count[72] == 3 && count[85] == 2 && count[99] == 0);

    /* 2. pehla dohraya letter - table yaad rakhta hai humne kya dekha */
    const char *s = "programming";
    int seen[26] = {0};
    char first = 0;
    for (const char *p = s; *p; p++) {
        if (seen[*p - 'a']) { first = *p; break; }
        seen[*p - 'a'] = 1;
    }
    printf("first repeated letter in \"%s\": %c\n", s, first);
    assert(first == 'r');

    /* 3. seema: Indian mobile number mein 10 digits hain -> 10^10 sambhav keys.
     *    Ints ke direct table ko 40 GB chahiye, bhale hi hum sirf 100 contacts rakhein.
     *    Isiliye hamein HASHING chahiye: bade key space ko chhote table mein dabao. */
    printf("direct table for 10-digit phone numbers would need %.0f GB of ints\n", 1e10 * sizeof(int) / 1e9);
    return 0;
}
