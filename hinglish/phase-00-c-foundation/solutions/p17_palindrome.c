/* Problem 17: Check karo string palindrome hai ya nahi, case aur saare
 *             non-alphanumeric characters ko ignore karke.
 *             "A man, a plan, a canal: Panama" -> true
 * Approach: dono siron se do pointers; bekaar chhodo; lowercase compare karo.
 * Time O(n), Space O(1)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static int is_alnum(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}
static char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

int is_palindrome(const char *s)
{
    size_t n = strlen(s);
    if (n == 0) return 1;
    const char *l = s, *r = s + n - 1;
    while (l < r) {
        if (!is_alnum(*l)) { l++; continue; }   /* left par bekaar chhodo  */
        if (!is_alnum(*r)) { r--; continue; }   /* right par bekaar chhodo */
        if (lower(*l) != lower(*r)) return 0;
        l++;
        r--;
    }
    return 1;
}

int main(void)
{
    assert(is_palindrome("A man, a plan, a canal: Panama"));
    assert(is_palindrome("racecar"));
    assert(!is_palindrome("race a car"));
    assert(is_palindrome(""));
    assert(is_palindrome(".,"));
    printf("p17 OK\n");
    return 0;
}
