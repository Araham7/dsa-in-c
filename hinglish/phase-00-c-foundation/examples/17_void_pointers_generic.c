/*
 * 17_void_pointers_generic.c
 * --------------------------
 * Topic : void* = "kisi bhi cheez ka pointer". Isse hum EK function likh sakte hain jo
 *         int, double, structs ... sab ke liye chale (C ka generics ka tareeka).
 *
 * Niyam:
 *   - void* ko seedha dereference nahi kar sakte (compiler ko size nahi pata).
 *   - Pehle asli type mein cast karo, ya memcpy se raw bytes khiskao.
 *   - Element ka SIZE bhejo taaki function ko pata ho kitne bytes sambhalne hain.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>   /* memcpy */

/* Generic swap: KISI BHI type ke liye chalta hai kyunki ye raw bytes swap karta hai */
void generic_swap(void *a, void *b, size_t size)
{
    unsigned char tmp[64];          /* is demo ke chhote types ke liye kaafi */
    if (size > sizeof tmp) return;  /* demo ko safe rakho */
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}

/* Generic linear search: index ya -1 return karta hai.
   'equal' ek function pointer hai jo jaanta hai do elements kaise compare karne hain. */
int generic_find(const void *base, size_t n, size_t size, const void *key,
                 int (*equal)(const void *, const void *))
{
    const unsigned char *bytes = base;         /* char* se hum byte arithmetic kar sakte hain */
    for (size_t i = 0; i < n; i++) {
        const void *elem = bytes + i * size;   /* element i ka address */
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

    /* C mein koi bhi object pointer bina cast ke void* mein aur wapas badalta hai */
    void *vp = &i1;
    int *ip = vp;
    printf("void* round trip: %d\n", *ip);
    return 0;
}
