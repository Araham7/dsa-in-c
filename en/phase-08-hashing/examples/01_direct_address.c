/* Example 01: Direct-address table - the "perfect" hash table.
 *
 * If keys are small integers (0..K-1), the key IS the index:
 *     table[key] = value         O(1), no collisions, no hash function.
 * Real life: hotel room keys hanging on a board where hook number = room number.
 *
 * Shown here:
 *   1. counting marks (0..100) of a class with a count array
 *   2. "seen" table for lowercase letters - first repeated character
 *   3. why this stops working when keys are big (phone numbers, strings)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int main(void)
{
    /* 1. histogram of marks: key = mark (0..100), value = how many students got it */
    int marks[] = {72, 85, 72, 90, 85, 72, 100, 0, 55};
    int n = sizeof marks / sizeof marks[0];
    int count[101] = {0};                     /* one slot per possible key */
    for (int i = 0; i < n; i++) count[marks[i]]++;
    printf("students with 72: %d, with 85: %d, with 99: %d\n", count[72], count[85], count[99]);
    assert(count[72] == 3 && count[85] == 2 && count[99] == 0);

    /* 2. first repeated letter - the table remembers what we have seen */
    const char *s = "programming";
    int seen[26] = {0};
    char first = 0;
    for (const char *p = s; *p; p++) {
        if (seen[*p - 'a']) { first = *p; break; }
        seen[*p - 'a'] = 1;
    }
    printf("first repeated letter in \"%s\": %c\n", s, first);
    assert(first == 'r');

    /* 3. the limit: an Indian mobile number has 10 digits -> 10^10 possible keys.
     *    A direct table of ints would need 40 GB, even if we store only 100 contacts.
     *    That is why we need HASHING: squeeze a huge key space into a small table. */
    printf("direct table for 10-digit phone numbers would need %.0f GB of ints\n", 1e10 * sizeof(int) / 1e9);
    return 0;
}
