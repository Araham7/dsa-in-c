/*
 * stack.h  -  हमारे stack मॉड्यूल का सार्वजनिक इंटरफ़ेस।
 * ------------------------------------------------
 * हेडर फ़ाइल में सिर्फ़ घोषणाएँ होती हैं: टाइप और फ़ंक्शन प्रोटोटाइप।
 * जो भी .c फ़ाइल stack इस्तेमाल करना चाहे वह करती है:   #include "stack.h"
 *
 * हेडर गार्ड: #ifndef / #define / #endif की तिकड़ी हेडर को
 * एक फ़ाइल में दो बार शामिल होने से रोकती है (वरना "redefinition" त्रुटियाँ आतीं)।
 */
#ifndef STACK_H
#define STACK_H

#include <stddef.h>   /* size_t */

typedef struct {
    int   *items;
    size_t top;        /* अभी स्टैक में कितने आइटम हैं */
    size_t capacity;
} Stack;

int  stack_init(Stack *s, size_t capacity);   /* 1 = ठीक, 0 = मेमोरी नहीं */
int  stack_push(Stack *s, int value);         /* 1 = ठीक, 0 = भरा      */
int  stack_pop(Stack *s, int *out);           /* 1 = ठीक, 0 = ख़ाली     */
int  stack_is_empty(const Stack *s);
void stack_free(Stack *s);

#endif /* STACK_H */
