/*
 * stack.h  -  hamare stack module ka PUBLIC INTERFACE.
 * ------------------------------------------------
 * Header file mein sirf declarations hote hain: types aur function prototypes.
 * Jo bhi .c file stack use karna chahe wo karti hai:   #include "stack.h"
 *
 * HEADER GUARD: #ifndef / #define / #endif ki tikdi header ko
 * ek file mein do baar include hone se rokti hai (warna "redefinition" errors aate).
 */
#ifndef STACK_H
#define STACK_H

#include <stddef.h>   /* size_t */

typedef struct {
    int   *items;
    size_t top;        /* abhi stack mein kitne items hain */
    size_t capacity;
} Stack;

int  stack_init(Stack *s, size_t capacity);   /* 1 = theek, 0 = memory nahi */
int  stack_push(Stack *s, int value);         /* 1 = theek, 0 = bhara      */
int  stack_pop(Stack *s, int *out);           /* 1 = theek, 0 = khaali     */
int  stack_is_empty(const Stack *s);
void stack_free(Stack *s);

#endif /* STACK_H */
