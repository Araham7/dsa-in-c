/*
 * 17_static_pool_list.c
 * ---------------------
 * Topic : A linked list WITHOUT malloc - nodes live in a fixed array and 'next'
 *         is an INDEX instead of a pointer (-1 means NULL).
 *
 * Why: embedded firmware often forbids malloc (fragmentation, no heap, hard
 * real-time guarantees). A pool of N nodes plus a FREE LIST of unused slots gives
 * O(1) allocate and release with fully predictable memory.
 *
 *   pool:   [0] [1] [2] [3] [4] ...
 *   free list: 0 -> 1 -> 2 -> 3 -> ... (initially every slot is free)
 *   alloc = pop from the free list,  release = push back onto it
 */

#include <stdio.h>
#include <assert.h>

#define POOL 8
#define NIL (-1)

typedef struct { int data, next; } Slot;

static Slot pool[POOL];
static int free_head;

void pool_init(void)
{
    for (int i = 0; i < POOL - 1; i++) pool[i].next = i + 1;   /* chain all slots */
    pool[POOL - 1].next = NIL;
    free_head = 0;
}

int pool_alloc(int value)
{
    if (free_head == NIL) return NIL;           /* pool exhausted */
    int i = free_head;
    free_head = pool[i].next;
    pool[i].data = value;
    pool[i].next = NIL;
    return i;
}

void pool_release(int i) { pool[i].next = free_head; free_head = i; }

/* list operations on indices */
void push_front(int *head, int v)
{
    int n = pool_alloc(v);
    assert(n != NIL);
    pool[n].next = *head;
    *head = n;
}

int remove_value(int *head, int v)
{
    for (int *link = head; *link != NIL; link = &pool[*link].next)
        if (pool[*link].data == v) {
            int dead = *link;
            *link = pool[dead].next;
            pool_release(dead);
            return 1;
        }
    return 0;
}

int count_free(void) { int c = 0; for (int i = free_head; i != NIL; i = pool[i].next) c++; return c; }

int main(void)
{
    pool_init();
    int head = NIL;
    for (int v = 1; v <= 5; v++) push_front(&head, v * 10);
    printf("list: ");
    for (int i = head; i != NIL; i = pool[i].next) printf("%d(slot %d) ", pool[i].data, i);
    printf("\n");
    assert(count_free() == POOL - 5);
    assert(remove_value(&head, 30) && !remove_value(&head, 99));
    assert(count_free() == POOL - 4);
    push_front(&head, 99);                       /* reuses the released slot */
    for (int v = 0; v < 3; v++) push_front(&head, v);
    assert(count_free() == 0 && pool_alloc(1) == NIL);   /* exhausted: reported, not a crash */
    printf("pool full, free slots = %d\n", count_free());
    return 0;
}
