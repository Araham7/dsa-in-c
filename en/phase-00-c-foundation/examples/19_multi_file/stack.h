/*
 * stack.h  -  PUBLIC INTERFACE of our stack module.
 * ------------------------------------------------
 * A header file contains declarations only: types and function prototypes.
 * Any .c file that wants to use the stack does:   #include "stack.h"
 *
 * HEADER GUARD: the #ifndef / #define / #endif trio prevents the header from
 * being included twice in one file (which would cause "redefinition" errors).
 */
#ifndef STACK_H
#define STACK_H

#include <stddef.h>   /* size_t */

typedef struct {
    int   *items;
    size_t top;        /* number of items currently in the stack */
    size_t capacity;
} Stack;

int  stack_init(Stack *s, size_t capacity);   /* 1 = ok, 0 = no memory */
int  stack_push(Stack *s, int value);         /* 1 = ok, 0 = full      */
int  stack_pop(Stack *s, int *out);           /* 1 = ok, 0 = empty     */
int  stack_is_empty(const Stack *s);
void stack_free(Stack *s);

#endif /* STACK_H */
