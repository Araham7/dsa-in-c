/*
 * 14_dynamic_array.c
 * ------------------
 * विषय : अपना बढ़ने वाला ऐरे बनाएँ (C++ vector / Python list जैसा)।
 *
 * विचार:
 *   - 'size' (उपयोग में एलिमेंट) और 'capacity' (आवंटित जगह) रखें
 *   - जब size == capacity, realloc से क्षमता दोगुनी करें
 *   - दोगुना करने से push_back औसतन O(1) होता है ("amortised O(1)") -> फ़ेज़ 1
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int    *data;      /* हीप ब्लॉक                  */
    size_t  size;      /* कितने एलिमेंट उपयोग में हैं  */
    size_t  capacity;  /* कितने एलिमेंट आ सकते हैं       */
} IntVector;

int vec_init(IntVector *v)
{
    v->size = 0;
    v->capacity = 4;                               /* छोटी शुरुआती क्षमता */
    v->data = malloc(v->capacity * sizeof *v->data);
    return v->data != NULL;                        /* 1 = ठीक, 0 = विफल */
}

int vec_push(IntVector *v, int value)
{
    if (v->size == v->capacity) {                  /* भरा है -> बढ़ाएँ */
        size_t new_cap = v->capacity * 2;
        int *tmp = realloc(v->data, new_cap * sizeof *tmp);
        if (tmp == NULL) return 0;                 /* पुराना डेटा अब भी सुरक्षित */
        v->data = tmp;
        v->capacity = new_cap;
        printf("   [grew capacity to %zu]\n", new_cap);
    }
    v->data[v->size++] = value;                    /* रखें फिर आकार बढ़ाएँ */
    return 1;
}

int vec_pop(IntVector *v, int *out)
{
    if (v->size == 0) return 0;                    /* pop करने को कुछ नहीं */
    *out = v->data[--v->size];
    return 1;
}

int vec_get(const IntVector *v, size_t index, int *out)
{
    if (index >= v->size) return 0;                /* सीमा जाँच */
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

    while (vec_pop(&v, &x)) printf("%d ", x);      /* उलटे क्रम में pop होते हैं */
    printf("\n");

    vec_free(&v);
    return 0;
}
