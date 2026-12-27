/*
 * 03_memory_layout.c
 * ------------------
 * বিষয় : ভেরিয়েবল মেমরিতে কোথায় থাকে: TEXT, DATA/BSS (static), HEAP, STACK।
 *
 *   High address  +------------------+
 *                 |      STACK       |  লোকাল ভেরিয়েবল, ফাংশন কল (নিচে বাড়ে)
 *                 |        |         |
 *                 |        v         |
 *                 |                  |
 *                 |        ^         |
 *                 |        |         |
 *                 |       HEAP       |  malloc()/free() মেমরি (ওপরে বাড়ে)
 *                 +------------------+
 *                 |   BSS / DATA     |  গ্লোবাল ও স্ট্যাটিক ভেরিয়েবল
 *                 +------------------+
 *   Low address   |  TEXT / RODATA   |  কম্পাইলড কোড + শুধু-পড়া-যায় ডেটা (স্ট্রিং লিটারাল)
 *                 +------------------+
 *
 * প্রতিবার চালালে সঠিক ঠিকানা বদলায় (ASLR নিরাপত্তা ব্যবস্থা) - এটা স্বাভাবিক।
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc, free */

int global_counter = 5;       /* DATA সেগমেন্ট: ইনিশিয়ালাইজ করা গ্লোবাল           */
int global_zero;              /* BSS  সেগমেন্ট: ইনিশিয়ালাইজ না করা গ্লোবাল (= 0)   */

void show_stack_growth(int depth)
{
    int local = depth;        /* প্রতিটি কল স্ট্যাকে নিজের কপি পায়  */
    printf("  depth %d : local variable at %p\n", depth, (void *)&local);
    if (depth < 3)
        show_stack_growth(depth + 1);   /* গভীর কল -> (সাধারণত) ছোট ঠিকানা */
}

int main(void)
{
    static int static_local = 10;          /* static: DATA-তে থাকে, স্ট্যাকে নয় */
    int stack_var = 20;                    /* সাধারণ লোকাল: স্ট্যাকে থাকে    */
    int *heap_var = malloc(sizeof(int));   /* হিপের কাছে 4 বাইট চায়           */

    if (heap_var == NULL) {                /* malloc ব্যর্থ হতে পারে -> সবসময় যাচাই করো     */
        printf("malloc failed\n");
        return 1;
    }
    *heap_var = 30;

    /* (কোডের ঠিকানা হলো ফাংশন পয়েন্টার; সেগুলো %p দিয়ে প্রিন্ট করা
       পোর্টেবল C নয়, তাই আমরা একটি স্ট্রিং লিটারাল দেখাই, যা মেমরির
       শুধু-পড়া অংশে কোডের ঠিক পাশেই থাকে।) */
    printf("RODATA: string literal       at %p\n", (void *)"hello");
    printf("DATA  : global_counter       at %p\n", (void *)&global_counter);
    printf("BSS   : global_zero (=%d)     at %p\n", global_zero, (void *)&global_zero);
    printf("DATA  : static_local         at %p\n", (void *)&static_local);
    printf("HEAP  : *heap_var            at %p\n", (void *)heap_var);
    printf("STACK : stack_var            at %p\n", (void *)&stack_var);

    printf("\nStack frames of recursive calls:\n");
    show_stack_growth(1);

    free(heap_var);    /* হিপ মেমরি ফেরত দাও। স্ট্যাক মেমরি নিজে থেকেই মুক্ত হয়। */
    return 0;
}
