/*
 * stack.h  -  আমাদের stack মডিউলের পাবলিক ইন্টারফেস।
 * ------------------------------------------------
 * হেডার ফাইলে শুধু ঘোষণা থাকে: টাইপ আর ফাংশন প্রোটোটাইপ।
 * যে .c ফাইল stack ব্যবহার করতে চায় সে লেখে:   #include "stack.h"
 *
 * হেডার গার্ড: #ifndef / #define / #endif ত্রয়ী হেডারকে
 * একটি ফাইলে দুবার যুক্ত হওয়া আটকায় (নইলে "redefinition" ত্রুটি হতো)।
 */
#ifndef STACK_H
#define STACK_H

#include <stddef.h>   /* size_t */

typedef struct {
    int   *items;
    size_t top;        /* এখন স্ট্যাকে কতগুলো আইটেম */
    size_t capacity;
} Stack;

int  stack_init(Stack *s, size_t capacity);   /* 1 = ঠিক, 0 = মেমরি নেই */
int  stack_push(Stack *s, int value);         /* 1 = ঠিক, 0 = ভরা      */
int  stack_pop(Stack *s, int *out);           /* 1 = ঠিক, 0 = খালি     */
int  stack_is_empty(const Stack *s);
void stack_free(Stack *s);

#endif /* STACK_H */
