/*
 * 14_dynamic_array.c
 * ------------------
 * বিষয় : নিজের বাড়তে পারা অ্যারে তৈরি (C++ vector / Python list-এর মতো)।
 *
 * ধারণা:
 *   - 'size' (ব্যবহৃত এলিমেন্ট) আর 'capacity' (বরাদ্দ জায়গা) রাখো
 *   - যখন size == capacity, realloc দিয়ে ক্ষমতা দ্বিগুণ করো
 *   - দ্বিগুণ করলে push_back গড়ে O(1) হয় ("amortised O(1)") -> ফেজ 1
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int    *data;      /* হিপ ব্লক                  */
    size_t  size;      /* কতগুলো এলিমেন্ট ব্যবহৃত  */
    size_t  capacity;  /* কতগুলো এলিমেন্ট ধরে       */
} IntVector;

int vec_init(IntVector *v)
{
    v->size = 0;
    v->capacity = 4;                               /* ছোট শুরুর ক্ষমতা */
    v->data = malloc(v->capacity * sizeof *v->data);
    return v->data != NULL;                        /* 1 = ঠিক, 0 = ব্যর্থ */
}

int vec_push(IntVector *v, int value)
{
    if (v->size == v->capacity) {                  /* ভরা -> বাড়াও */
        size_t new_cap = v->capacity * 2;
        int *tmp = realloc(v->data, new_cap * sizeof *tmp);
        if (tmp == NULL) return 0;                 /* পুরোনো ডেটা এখনো নিরাপদ */
        v->data = tmp;
        v->capacity = new_cap;
        printf("   [grew capacity to %zu]\n", new_cap);
    }
    v->data[v->size++] = value;                    /* রাখো তারপর আকার বাড়াও */
    return 1;
}

int vec_pop(IntVector *v, int *out)
{
    if (v->size == 0) return 0;                    /* pop করার কিছু নেই */
    *out = v->data[--v->size];
    return 1;
}

int vec_get(const IntVector *v, size_t index, int *out)
{
    if (index >= v->size) return 0;                /* সীমা যাচাই */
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

    while (vec_pop(&v, &x)) printf("%d ", x);      /* উল্টো ক্রমে pop হয় */
    printf("\n");

    vec_free(&v);
    return 0;
}
