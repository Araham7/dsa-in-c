/*
 * 17_void_pointers_generic.c
 * --------------------------
 * Topic : void* = "pointer to anything". Lets us write ONE function that works
 *         for int, double, structs ... (C's way of doing generics).
 *
 * Rules:
 *   - You cannot dereference a void* directly (compiler doesn't know the size).
 *   - Cast it to the real type first, or move raw bytes with memcpy.
 *   - Pass the element SIZE so the function knows how many bytes to handle.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>   /* memcpy */

/* Generic swap: works for ANY type because it swaps raw bytes */
void generic_swap(void *a, void *b, size_t size)
{
    unsigned char tmp[64];          /* enough for small types in this demo */
    if (size > sizeof tmp) return;  /* keep demo safe */
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}

/* Generic linear search: returns index or -1.
   'equal' is a function pointer that knows how to compare two elements. */
int generic_find(const void *base, size_t n, size_t size, const void *key,
                 int (*equal)(const void *, const void *))
{
    const unsigned char *bytes = base;         /* char* lets us do byte arithmetic */
    for (size_t i = 0; i < n; i++) {
        const void *elem = bytes + i * size;   /* address of element i */
        if (equal(elem, key))
            return (int)i;
    }
    return -1;
}

int int_equal(const void *a, const void *b)    { return *(const int *)a == *(const int *)b; }
int double_equal(const void *a, const void *b) { return *(const double *)a == *(const double *)b; }

typedef struct { int id; char name[16]; } Item;
int item_id_equal(const void *a, const void *b)
{
    return ((const Item *)a)->id == ((const Item *)b)->id;
}

int main(void)
{
    int i1 = 1, i2 = 2;
    double d1 = 1.5, d2 = 9.75;
    generic_swap(&i1, &i2, sizeof(int));
    generic_swap(&d1, &d2, sizeof(double));
    printf("ints swapped   : %d %d\n", i1, i2);
    printf("doubles swapped: %.2f %.2f\n", d1, d2);

    int nums[] = {4, 8, 15, 16, 23, 42};
    int key = 16;
    printf("find 16 in ints -> index %d\n",
           generic_find(nums, 6, sizeof(int), &key, int_equal));

    double reals[] = {0.5, 2.25, 3.0};
    double dk = 3.0;
    printf("find 3.0 in doubles -> index %d\n",
           generic_find(reals, 3, sizeof(double), &dk, double_equal));

    Item items[] = { {101, "pen"}, {202, "book"}, {303, "lamp"} };
    Item want = { .id = 202 };
    int idx = generic_find(items, 3, sizeof(Item), &want, item_id_equal);
    printf("find id 202 in items -> index %d (%s)\n", idx, idx >= 0 ? items[idx].name : "-");

    /* Any object pointer converts to void* and back without a cast in C */
    void *vp = &i1;
    int *ip = vp;
    printf("void* round trip: %d\n", *ip);
    return 0;
}
