/*
 * 15_add_two_numbers.c
 * --------------------
 * Topic : Linked lists se bade numbers ka ganit. Har node ek digit hai,
 *         ULTE kram mein store (sabse kam significant digit pehle):
 *   342 + 465 = 807:   (2 -> 4 -> 3) + (5 -> 6 -> 4) = 7 -> 0 -> 8
 * Ulta kram humein head se carry ke saath jodne deta hai - bilkul haath se
 * sabse daaye column se jodne jaisa. KISI BHI length ke numbers chalte hain.
 */

#include <assert.h>
#include <string.h>
#include "list_util.h"

Node *add(const Node *a, const Node *b)
{
    Node dummy = {0, NULL}, *tail = &dummy;
    int carry = 0;
    while (a || b || carry) {
        int s = carry + (a ? a->data : 0) + (b ? b->data : 0);
        tail->next = new_node(s % 10);
        tail = tail->next;
        carry = s / 10;
        if (a) a = a->next;
        if (b) b = b->next;
    }
    return dummy.next;
}

/* "12345" -> 5 -> 4 -> 3 -> 2 -> 1 */
Node *from_string(const char *s)
{
    Node *h = NULL;
    for (; *s; s++) { Node *n = new_node(*s - '0'); n->next = h; h = n; }
    return h;
}

void to_string(const Node *h, char *out)
{
    int k = 0;
    for (; h; h = h->next) out[k++] = (char)('0' + h->data);
    out[k] = '\0';
    for (int l = 0, r = k - 1; l < r; l++, r--) { char t = out[l]; out[l] = out[r]; out[r] = t; }
}

int main(void)
{
    char buf[200];
    Node *a = from_string("342"), *b = from_string("465"), *s = add(a, b);
    to_string(s, buf);
    assert(strcmp(buf, "807") == 0);
    free_list(&a); free_list(&b); free_list(&s);

    a = from_string("99999999999999999999");
    b = from_string("1");
    s = add(a, b);
    to_string(s, buf);
    printf("99999999999999999999 + 1 = %s\n", buf);
    assert(strcmp(buf, "100000000000000000000") == 0);
    free_list(&a); free_list(&b); free_list(&s);

    for (long long x = 0; x < 3000; x += 37)
        for (long long y = 0; y < 3000; y += 53) {
            char sx[24], sy[24], sz[24];
            snprintf(sx, sizeof sx, "%lld", x); snprintf(sy, sizeof sy, "%lld", y); snprintf(sz, sizeof sz, "%lld", x + y);
            a = from_string(sx); b = from_string(sy); s = add(a, b);
            to_string(s, buf);
            assert(strcmp(buf, sz) == 0);
            free_list(&a); free_list(&b); free_list(&s);
        }
    return 0;
}
