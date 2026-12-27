/*
 * 01_array_operations.c
 * ---------------------
 * Topic : Array par basic operations aur unki keemat.
 *
 *   access a[i]           O(1)   address = base + i * size
 *   update a[i] = x       O(1)
 *   search (unsorted)     O(n)
 *   index pos par insert  O(n)   pehle a[pos..n-1] ko ek kadam RIGHT khiskao
 *   index pos par delete  O(n)   a[pos+1..n-1] ko ek kadam LEFT khiskao
 *   AAKHIR mein insert/delete  O(1)   (agar capacity ho)
 *
 *   insert 99 at pos 2:  [10 20 30 40 __]  ->  [10 20 __ 30 40]  ->  [10 20 99 30 40]
 *                                     PEECHE se khiskao taaki kuch overwrite na ho
 */

#include <stdio.h>
#include <assert.h>

#define CAP 10

void print(const char *msg, const int *a, int n)
{
    printf("%-22s[", msg);
    for (int i = 0; i < n; i++) printf(i ? " %d" : "%d", a[i]);
    printf("]  (n=%d)\n", n);
}

/* safal hone par 1 return karta hai, bhara ho ya galat position ho to 0 */
int insert_at(int *a, int *n, int cap, int pos, int value)
{
    if (*n >= cap || pos < 0 || pos > *n) return 0;
    for (int i = *n; i > pos; i--)      /* right khiskao, AAKHIR se shuru karke */
        a[i] = a[i - 1];
    a[pos] = value;
    (*n)++;
    return 1;
}

int delete_at(int *a, int *n, int pos)
{
    if (pos < 0 || pos >= *n) return 0;
    for (int i = pos; i < *n - 1; i++)  /* left khiskao, pos se shuru karke */
        a[i] = a[i + 1];
    (*n)--;
    return 1;
}

int search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) if (a[i] == key) return i;
    return -1;
}

/* key ki SAARI ghatnaayein ek O(n) pass mein delete (O(n^2) baar-baar deletes nahi) */
int delete_all(int *a, int n, int key)
{
    int w = 0;
    for (int r = 0; r < n; r++)
        if (a[r] != key) a[w++] = a[r];
    return w;
}

int main(void)
{
    int a[CAP] = {10, 20, 30, 40};
    int n = 4;
    print("start", a, n);

    insert_at(a, &n, CAP, 2, 99);   print("insert 99 at 2", a, n);
    insert_at(a, &n, CAP, 0, 5);    print("insert 5 at 0", a, n);
    insert_at(a, &n, CAP, n, 77);   print("insert 77 at end", a, n);
    delete_at(a, &n, 1);            print("delete index 1", a, n);
    printf("search 40 -> index %d, search 1 -> %d\n", search(a, n, 40), search(a, n, 1));

    int b[] = {3, 1, 3, 3, 2, 3};
    int m = delete_all(b, 6, 3);
    print("delete all 3s", b, m);
    assert(m == 2 && b[0] == 1 && b[1] == 2);
    return 0;
}
