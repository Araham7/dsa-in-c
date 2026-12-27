/*
 * 14_dynamic_array.c
 * ------------------
 * Topic : Build our own growable array (like C++ vector / Python list).
 *
 * Idea:
 *   - keep 'size' (elements used) and 'capacity' (space allocated)
 *   - when size == capacity, DOUBLE the capacity with realloc
 *   - doubling makes push_back O(1) on average ("amortised O(1)") -> Phase 1
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int    *data;      /* heap block                  */
    size_t  size;      /* how many elements are used  */
    size_t  capacity;  /* how many elements fit       */
} IntVector;

int vec_init(IntVector *v)
{
    v->size = 0;
    v->capacity = 4;                               /* small starting capacity */
    v->data = malloc(v->capacity * sizeof *v->data);
    return v->data != NULL;                        /* 1 = ok, 0 = failed */
}

int vec_push(IntVector *v, int value)
{
    if (v->size == v->capacity) {                  /* full -> grow */
        size_t new_cap = v->capacity * 2;
        int *tmp = realloc(v->data, new_cap * sizeof *tmp);
        if (tmp == NULL) return 0;                 /* old data still safe */
        v->data = tmp;
        v->capacity = new_cap;
        printf("   [grew capacity to %zu]\n", new_cap);
    }
    v->data[v->size++] = value;                    /* store then increase size */
    return 1;
}

int vec_pop(IntVector *v, int *out)
{
    if (v->size == 0) return 0;                    /* nothing to pop */
    *out = v->data[--v->size];
    return 1;
}

int vec_get(const IntVector *v, size_t index, int *out)
{
    if (index >= v->size) return 0;                /* bounds check */
    *out = v->data[index];
    return 1;
}

void vec_free(IntVector *v)
{
    free(v->data);
    v->data = NULL;
    v->size = v->capacity = 0;
}

int main(void)
{
    IntVector v;
    if (!vec_init(&v)) return 1;

    for (int i = 1; i <= 10; i++) {
        printf("push %d\n", i * 10);
        vec_push(&v, i * 10);
    }
    printf("size=%zu capacity=%zu\n", v.size, v.capacity);

    int x;
    if (vec_get(&v, 3, &x)) printf("element at index 3 = %d\n", x);
    if (!vec_get(&v, 50, &x)) printf("index 50 is out of bounds (safely rejected)\n");

    while (vec_pop(&v, &x)) printf("%d ", x);      /* pops in reverse order */
    printf("\n");

    vec_free(&v);
    return 0;
}
